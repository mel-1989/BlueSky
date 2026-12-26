// SPDX-License-Identifier: LGPL-2.1-or-later
// Run 016 verifier probes (V-r016-opus). Not for merging.

#include <atomic>
#include <functional>
#include <chrono>
#include <thread>

#include <gtest/gtest.h>

#include "App/AgentTurnGuard.h"
#include "App/Application.h"
#include "App/AutoTransaction.h"
#include "App/Document.h"
#include "App/DocumentObject.h"
#include "App/FeatureTest.h"
#include "App/PropertyStandard.h"
#include <Base/Exception.h>
#include <Base/Interpreter.h>
#include "App/FeaturePython.h"
#include <src/App/InitApplication.h>

using namespace std::chrono_literals;

namespace
{
std::atomic<bool> g_started {false};
std::atomic<int> g_loops {3000};
}  // namespace

namespace App
{
class VProbeLoopWriter: public App::DocumentObject
{
    PROPERTY_HEADER_WITH_OVERRIDE(App::VProbeLoopWriter);

public:
    App::PropertyInteger Value;
    VProbeLoopWriter()
    {
        ADD_PROPERTY(Value, (0));
    }
    bool canRecomputeOnWorker() const override
    {
        return true;
    }
    App::DocumentObjectExecReturn* execute() override
    {
        g_started = true;
        for (int i = 1; i <= g_loops; ++i) {
            Value.setValue(i);
            std::this_thread::yield();
        }
        return StdReturn;
    }
};
}  // namespace App

PROPERTY_SOURCE(App::VProbeLoopWriter, App::DocumentObject)

class VProbe: public ::testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        tests::initApplication();
        static bool registered = false;
        if (!registered) {
            App::VProbeLoopWriter::init();
            registered = true;
        }
    }
    void SetUp() override
    {
        _name = App::GetApplication().getUniqueDocumentName("vprobe");
        _doc = App::GetApplication().newDocument(_name.c_str(), "testUser");
        App::GetApplication().setActiveDocument(_doc);
        _a = static_cast<App::FeatureTest*>(_doc->addObject("App::FeatureTest", "A"));
        _doc->commitTransaction();
        _doc->clearUndos();
    }
    void TearDown() override
    {
        App::AutoTransaction::waitForRecompute(_doc->getName(), 30s);
        if (App::AgentTurnGuard::isActive(*_doc)) {
            App::AgentTurnGuard::end(*_doc, false, 5s);
        }
        App::GetApplication().closeDocument(_name.c_str());
    }
    std::string _name;
    App::Document* _doc {};
    App::FeatureTest* _a {};
};

// Worker writes a property in a loop while the main thread does nested open/abort cycles.
static void workerVsNestedAbort(App::Document* doc, App::FeatureTest* a, bool guarded, int& finalValue, bool& sawEscape)
{
    auto* w = static_cast<App::VProbeLoopWriter*>(doc->addObject("App::VProbeLoopWriter", "W"));
    doc->commitTransaction();
    doc->clearUndos();
    ASSERT_EQ(w->Value.getValue(), 0);
    if (guarded) {
        App::AgentTurnGuard::begin(*doc, "turn");
    }
    else {
        doc->openTransaction("plain outer");
    }
    a->Integer.setValue(1);
    g_started = false;
    w->touch();
    App::GetApplication().queueRecomputeRequest(App::RecomputeRequest::fromDocumentObject(*w));
    while (!g_started) {
        std::this_thread::yield();
    }
    for (int i = 0; i < 300; ++i) {
        doc->openTransaction("nested");
        a->Integer.setValue(100 + i);
        doc->abortTransaction();
    }
    ASSERT_TRUE(App::AutoTransaction::waitForRecompute(doc->getName(), 30s));
    if (guarded) {
        auto rep = App::AgentTurnGuard::end(*doc, false, 10s);
        EXPECT_FALSE(rep.refused);
    }
    else {
        doc->abortTransaction();
    }
    finalValue = static_cast<int>(w->Value.getValue());
    sawEscape = finalValue != 0;
}

TEST_F(VProbe, GuardedWorkerVsNestedAbortRejectRestoresWorkerWrites)
{
    int v = -1;
    bool escape = false;
    workerVsNestedAbort(_doc, _a, true, v, escape);
    EXPECT_FALSE(escape) << "worker writes escaped the guarded turn: Value=" << v;
    EXPECT_EQ(_a->Integer.getValue(), 4711);
}

TEST_F(VProbe, PlainWorkerVsNestedAbortBaseline)
{
    int v = -1;
    bool escape = false;
    workerVsNestedAbort(_doc, _a, false, v, escape);
    // Informational: plain FreeCAD path under the same concurrency.
    std::printf("VPROBE plain final worker value=%d escape=%d\n", v, int(escape));
}


namespace
{
std::atomic<bool> g_gateStarted {false};
std::atomic<bool> g_gateOpen {true};
}  // namespace

namespace App
{
class VProbeGateWriter: public App::DocumentObject
{
    PROPERTY_HEADER_WITH_OVERRIDE(App::VProbeGateWriter);

public:
    App::PropertyInteger Value;
    VProbeGateWriter()
    {
        ADD_PROPERTY(Value, (0));
    }
    bool canRecomputeOnWorker() const override
    {
        return true;
    }
    App::DocumentObjectExecReturn* execute() override
    {
        g_gateStarted = true;
        while (!g_gateOpen) {
            std::this_thread::sleep_for(1ms);
        }
        Value.setValue(77);
        return StdReturn;
    }
};
}  // namespace App
PROPERTY_SOURCE(App::VProbeGateWriter, App::DocumentObject)

class VProbe2: public VProbe
{
protected:
    static void SetUpTestSuite()
    {
        VProbe::SetUpTestSuite();
        static bool registered = false;
        if (!registered) {
            App::VProbeGateWriter::init();
            registered = true;
        }
    }
    void TearDown() override
    {
        g_gateOpen = true;
        VProbe::TearDown();
    }
    void makeGate()
    {
        _doc->addObject("App::VProbeGateWriter", "G");
        _doc->commitTransaction();
        _doc->clearUndos();
    }
    App::VProbeGateWriter* startGatedWorker()
    {
        auto* w = static_cast<App::VProbeGateWriter*>(_doc->getObject("G"));
        g_gateStarted = false;
        g_gateOpen = false;
        w->touch();
        App::GetApplication().queueRecomputeRequest(App::RecomputeRequest::fromDocumentObject(*w));
        while (!g_gateStarted) {
            std::this_thread::yield();
        }
        return w;
    }
    void finishWorker()
    {
        g_gateOpen = true;
        ASSERT_TRUE(App::AutoTransaction::waitForRecompute(_doc->getName(), 10s));
    }
};

static double secondsOf(const std::function<void()>& f)
{
    auto t0 = std::chrono::steady_clock::now();
    f();
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
}

// Timeout path: nested abort while the worker is stuck past nestedWait.
TEST_F(VProbe2, TimeoutSkippedNestedAbortThenRejectIsExact)
{
    makeGate();
    App::AgentTurnGuard::begin(*_doc, "turn");
    _a->Integer.setValue(1);
    _doc->openTransaction("n1");
    _a->Integer.setValue(2);
    auto* w = startGatedWorker();
    double s = secondsOf([&] { _doc->abortTransaction(); });
    std::printf("VPROBE2 skipped-abort wait=%.2fs a=%ld\n", s, _a->Integer.getValue());
    EXPECT_GE(s, 9.5);
    EXPECT_EQ(_a->Integer.getValue(), 2) << "skipped abort must not roll back";
    auto st = App::AgentTurnGuard::peek(*_doc);
    EXPECT_EQ(st.workerRefusals, 1);
    EXPECT_FALSE(st.tampering.empty());
    finishWorker();
    EXPECT_EQ(w->Value.getValue(), 77);
    auto rep = App::AgentTurnGuard::end(*_doc, false);
    EXPECT_FALSE(rep.refused);
    EXPECT_EQ(_a->Integer.getValue(), 4711);
    EXPECT_EQ(w->Value.getValue(), 0) << "worker write rolled back by reject";
    EXPECT_EQ(_doc->getAvailableUndos(), 0);
}

TEST_F(VProbe2, TimeoutSkippedNestedOpenAndCommitThenRejectIsExact)
{
    makeGate();
    App::AgentTurnGuard::begin(*_doc, "turn");
    _a->Integer.setValue(1);
    auto* w = startGatedWorker();
    double s1 = secondsOf([&] { _doc->openTransaction("skipped"); });
    _a->Integer.setValue(2);
    double s2 = secondsOf([&] { _doc->commitTransaction(); });
    std::printf("VPROBE2 skipped-open wait=%.2fs skipped-commit wait=%.2fs\n", s1, s2);
    finishWorker();
    auto st = App::AgentTurnGuard::peek(*_doc);
    EXPECT_EQ(st.workerRefusals, 2);
    // A later abort finds no savepoint (open was skipped): nothing rolled back, counted as stray.
    _doc->abortTransaction();
    EXPECT_EQ(_a->Integer.getValue(), 2);
    auto rep = App::AgentTurnGuard::end(*_doc, false);
    EXPECT_EQ(_a->Integer.getValue(), 4711);
    EXPECT_EQ(w->Value.getValue(), 0);
    EXPECT_EQ(_doc->getAvailableUndos(), 0);
    EXPECT_EQ(rep.workerRefusals, 2);
}

// Informational: after a skipped abort, the C++ API still lets the caller commit (only the report says so).
TEST_F(VProbe2, TimeoutSkippedAbortThenCommitIsAllowedInCpp)
{
    makeGate();
    App::AgentTurnGuard::begin(*_doc, "turn");
    _doc->openTransaction("n1");
    _a->Integer.setValue(2);
    startGatedWorker();
    _doc->abortTransaction();
    finishWorker();
    auto rep = App::AgentTurnGuard::end(*_doc, true);
    std::printf("VPROBE2 commit-after-skipped-abort committed=%d undoEntries=%d a=%ld tampering=%zu\n",
                int(rep.committed), rep.undoEntries, _a->Integer.getValue(), rep.tampering.size());
}

// GIL: worker runs a FeaturePython execute (needs the GIL) while Python code on the main thread
// does a nested open (holds the GIL inside settleWorker).
TEST_F(VProbe2, PythonFeatureOnWorkerVsNestedOpenFromPython)
{
    std::string setup = std::string("import FreeCAD as App, time\n"
        "class _VP:\n"
        "    def __init__(self, obj):\n"
        "        obj.Proxy = self\n"
        "        obj.addProperty('App::PropertyInteger', 'V')\n"
        "    def supportsAsyncRecompute(self, obj):\n"
        "        return True\n"
        "    def execute(self, obj):\n"
        "        time.sleep(0.3)\n"
        "        obj.V = 5\n"
        "_vdoc = App.getDocument('") + _name + "')\n"
        "_vpf = _vdoc.addObject('App::FeaturePython', 'PF')\n"
        "_VP(_vpf)\n";
    Base::Interpreter().runString(setup.c_str());
    auto* pf = _doc->getObject("PF");
    ASSERT_NE(pf, nullptr);
    _doc->commitTransaction();
    _doc->clearUndos();
    std::printf("VPROBE2 PF canRecomputeOnWorker=%d\n", int(pf->canRecomputeOnWorker()));
    App::AgentTurnGuard::begin(*_doc, "turn");
    _a->Integer.setValue(1);
    pf->touch();
    App::GetApplication().queueRecomputeRequest(App::RecomputeRequest::fromDocumentObject(*pf));
    std::this_thread::sleep_for(100ms);  // worker is inside time.sleep (GIL released)
    double s = secondsOf([&] {
        Base::Interpreter().runString("_vdoc.openTransaction('nested from python')\n_vdoc.getObject('A').Integer = 2\n_vdoc.commitTransaction()\n");
    });
    ASSERT_TRUE(App::AutoTransaction::waitForRecompute(_doc->getName(), 30s));
    auto st = App::AgentTurnGuard::peek(*_doc);
    std::printf("VPROBE2 python nested open wait=%.2fs workerRefusals=%d tampering=%zu\n", s, st.workerRefusals,
                st.tampering.size());
    auto rep = App::AgentTurnGuard::end(*_doc, false);
    EXPECT_EQ(_a->Integer.getValue(), 4711);
}

// Residual named by the implementer: another thread keeps queueing worker recomputes while the
// main thread does nested aborts.
TEST_F(VProbe2, ResidualOtherThreadQueuesDuringNestedAborts)
{
    auto* w = static_cast<App::VProbeLoopWriter*>(_doc->addObject("App::VProbeLoopWriter", "W"));
    _doc->commitTransaction();
    _doc->clearUndos();
    g_loops = 300;
    App::AgentTurnGuard::begin(*_doc, "turn");
    _a->Integer.setValue(1);
    std::atomic<bool> stop {false};
    std::thread q([&] {
        for (int i = 0; i < 40 && !stop; ++i) {
            w->touch();
            App::GetApplication().queueRecomputeRequest(App::RecomputeRequest::fromDocumentObject(*w));
            std::this_thread::sleep_for(2ms);
        }
    });
    for (int i = 0; i < 200; ++i) {
        _doc->openTransaction("nested");
        _a->Integer.setValue(100 + i);
        _doc->abortTransaction();
    }
    stop = true;
    q.join();
    ASSERT_TRUE(App::AutoTransaction::waitForRecompute(_doc->getName(), 30s));
    auto rep = App::AgentTurnGuard::end(*_doc, false);
    g_loops = 3000;
    std::printf("VPROBE2 residual final=%ld workerRefusals=%d\n", w->Value.getValue(), rep.workerRefusals);
    EXPECT_EQ(w->Value.getValue(), 0) << "residual: worker write escaped";
}

// Round 3: settleWorker from a plain std::thread (no Python thread state, GIL not held).
TEST_F(VProbe2, SettleFromNonPythonThread)
{
    makeGate();
    App::AgentTurnGuard::begin(*_doc, "turn");
    _a->Integer.setValue(1);
    startGatedWorker();
    double s = 0;
    std::thread t([&] { s = secondsOf([&] { _doc->openTransaction("from std::thread"); }); });
    std::this_thread::sleep_for(300ms);
    g_gateOpen = true;
    t.join();
    ASSERT_TRUE(App::AutoTransaction::waitForRecompute(_doc->getName(), 10s));
    auto st = App::AgentTurnGuard::peek(*_doc);
    std::printf("VPROBE3 std::thread nested open wait=%.2fs refusals=%d opens=%d\n", s, st.workerRefusals, st.nestedOpens);
    EXPECT_EQ(st.workerRefusals, 0);
    EXPECT_EQ(st.nestedOpens, 1);
    auto rep = App::AgentTurnGuard::end(*_doc, false);
    EXPECT_EQ(_a->Integer.getValue(), 4711);
}

// Round 3: nested open from a Python threading.Thread (holds the GIL, not the main thread)
// while a Python feature recomputes on the worker.
TEST_F(VProbe2, SettleFromPythonThreadWithPythonFeatureOnWorker)
{
    std::string setup = std::string("import FreeCAD as App, time, threading\n"
        "class _VP3:\n"
        "    def __init__(self, obj):\n"
        "        obj.Proxy = self\n"
        "        obj.addProperty('App::PropertyInteger', 'V')\n"
        "    def supportsAsyncRecompute(self, obj):\n"
        "        return True\n"
        "    def execute(self, obj):\n"
        "        time.sleep(0.3)\n"
        "        obj.V = 5\n"
        "_v3doc = App.getDocument('") + _name + "')\n"
        "_v3pf = _v3doc.addObject('App::FeaturePython', 'PF3')\n"
        "_VP3(_v3pf)\n";
    Base::Interpreter().runString(setup.c_str());
    auto* pf = _doc->getObject("PF3");
    ASSERT_NE(pf, nullptr);
    _doc->commitTransaction();
    _doc->clearUndos();
    App::AgentTurnGuard::begin(*_doc, "turn");
    _a->Integer.setValue(1);
    pf->touch();
    App::GetApplication().queueRecomputeRequest(App::RecomputeRequest::fromDocumentObject(*pf));
    std::this_thread::sleep_for(100ms);
    double s = secondsOf([&] {
        Base::Interpreter().runString(
            "def _v3f():\n"
            "    _v3doc.openTransaction('from python thread')\n"
            "    _v3doc.getObject('A').Integer = 2\n"
            "    _v3doc.commitTransaction()\n"
            "_v3t = threading.Thread(target=_v3f)\n_v3t.start()\n_v3t.join()\n");
    });
    ASSERT_TRUE(App::AutoTransaction::waitForRecompute(_doc->getName(), 30s));
    auto st = App::AgentTurnGuard::peek(*_doc);
    std::printf("VPROBE3 python-thread nested open+commit wait=%.2fs refusals=%d opens=%d commits=%d\n", s,
                st.workerRefusals, st.nestedOpens, st.nestedCommits);
    EXPECT_EQ(st.workerRefusals, 0);
    EXPECT_LT(s, 5.0);
    auto rep = App::AgentTurnGuard::end(*_doc, false);
    EXPECT_EQ(_a->Integer.getValue(), 4711);
}

// Round 3: abort-on-tamper must not fire for non-tampering counters.
TEST_F(VProbe2, StrayEmptyAndLockedClosesStillCommit)
{
    App::AgentTurnGuard::begin(*_doc, "turn");
    _doc->commitTransaction();            // empty close, nothing open
    _a->Integer.setValue(1);
    _doc->abortTransaction();             // stray abort: no savepoint
    _doc->commitTransaction();            // stray close with pending changes
    {
        App::TransactionLocker locker(_doc);
        _doc->openTransaction("locked open");   // locked open
    }
    _doc->openTransaction("n");
    _a->Integer.setValue(2);
    _doc->commitTransaction();
    auto rep = App::AgentTurnGuard::end(*_doc, true);
    std::printf("VPROBE3 nontamper committed=%d entries=%d empty=%d stray=%d locked=%d tampering=%zu reason='%s'\n",
                int(rep.committed), rep.undoEntries, rep.emptyCloses, rep.strayCloses, rep.lockedOpens,
                rep.tampering.size(), rep.reason.c_str());
    EXPECT_TRUE(rep.committed);
    EXPECT_EQ(rep.undoEntries, 1);
    EXPECT_TRUE(rep.tampering.empty());
    EXPECT_EQ(_a->Integer.getValue(), 2);
}
