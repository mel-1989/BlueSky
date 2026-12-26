// SPDX-License-Identifier: LGPL-2.1-or-later
// Verifier probe (V-r016-sonnet): worker writes racing nested savepoints.
#include <atomic>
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
#include <src/App/InitApplication.h>
using namespace std::chrono_literals;
namespace App {
static std::atomic<bool> g_started{false};
class VStressWriter: public App::DocumentObject
{
    PROPERTY_HEADER_WITH_OVERRIDE(App::VStressWriter);
public:
    App::PropertyInteger Value;
    VStressWriter() { ADD_PROPERTY(Value, (0)); }
    bool canRecomputeOnWorker() const override { return true; }
    App::DocumentObjectExecReturn* execute() override
    {
        g_started = true;
        for (int i = 1; i <= 400; ++i) {
            Value.setValue(i);
            std::this_thread::sleep_for(500us);
        }
        return StdReturn;
    }
};
}
PROPERTY_SOURCE(App::VStressWriter, App::DocumentObject)

class VStress: public ::testing::Test
{
protected:
    static void SetUpTestSuite() { tests::initApplication(); static bool r=false; if(!r){App::VStressWriter::init(); r=true;} }
    void SetUp() override {
        name = App::GetApplication().getUniqueDocumentName("vstress");
        doc = App::GetApplication().newDocument(name.c_str(), "u");
        App::GetApplication().setActiveDocument(doc);
        a = static_cast<App::FeatureTest*>(doc->addObject("App::FeatureTest", "A"));
        w = static_cast<App::VStressWriter*>(doc->addObject("App::VStressWriter", "W"));
    }
    void TearDown() override {
        if (App::AgentTurnGuard::isActive(*doc)) App::AgentTurnGuard::end(*doc, false, 20s);
        App::GetApplication().closeDocument(name.c_str());
    }
    std::string name; App::Document* doc{}; App::FeatureTest* a{}; App::VStressWriter* w{};
};

TEST_F(VStress, WorkerWritesWhileMainNestsAndAborts)
{
    a->Integer.setValue(5);
    doc->openTransaction("h"); a->Integer.setValue(6); doc->commitTransaction();
    const int before = doc->getAvailableUndos();
    App::g_started = false;
    App::AgentTurnGuard::begin(*doc, "turn");
    w->touch();
    App::GetApplication().queueRecomputeRequest(App::RecomputeRequest::fromDocumentObject(*w));
    for (int i = 0; i < 2000 && !App::g_started; ++i) std::this_thread::sleep_for(1ms);
    ASSERT_TRUE(App::g_started);
    for (int i = 0; i < 60; ++i) {
        doc->openTransaction("n");
        a->Integer.setValue(100 + i);
        if (i % 2) doc->abortTransaction(); else doc->commitTransaction();
        std::this_thread::sleep_for(2ms);
    }
    auto r = App::AgentTurnGuard::end(*doc, false, 20s);
    EXPECT_FALSE(r.refused);
    EXPECT_EQ(a->Integer.getValue(), 6);
    EXPECT_EQ(w->Value.getValue(), 0) << "worker write must be rolled back by end(abort)";
    EXPECT_EQ(doc->getAvailableUndos(), before);
}

TEST_F(VStress, WorkerWritesWhileMainNestsAndCommits)
{
    App::g_started = false;
    App::AgentTurnGuard::begin(*doc, "turn");
    w->touch();
    App::GetApplication().queueRecomputeRequest(App::RecomputeRequest::fromDocumentObject(*w));
    for (int i = 0; i < 2000 && !App::g_started; ++i) std::this_thread::sleep_for(1ms);
    for (int i = 0; i < 60; ++i) {
        doc->openTransaction("n");
        a->Integer.setValue(100 + i);
        if (i % 3 == 0) doc->abortTransaction(); else doc->commitTransaction();
        std::this_thread::sleep_for(2ms);
    }
    auto r = App::AgentTurnGuard::end(*doc, true, 20s);
    EXPECT_TRUE(r.committed);
    EXPECT_EQ(doc->getAvailableUndos(), 1);
    EXPECT_EQ(w->Value.getValue(), 400);
    EXPECT_TRUE(doc->undo());
    EXPECT_EQ(w->Value.getValue(), 0);
    EXPECT_EQ(a->Integer.getValue(), 4711);
}

// object add/remove from main thread while the worker writes (structural change race on activeUndoTransaction)
TEST_F(VStress, MainRemovesObjectsWhileWorkerWrites)
{
    App::g_started = false;
    App::AgentTurnGuard::begin(*doc, "turn");
    w->touch();
    App::GetApplication().queueRecomputeRequest(App::RecomputeRequest::fromDocumentObject(*w));
    for (int i = 0; i < 2000 && !App::g_started; ++i) std::this_thread::sleep_for(1ms);
    for (int i = 0; i < 40; ++i) {
        doc->openTransaction("n");
        auto* o = doc->addObject("App::FeatureTest", "T");
        doc->removeObject(o->getNameInDocument());
        if (i % 2) doc->abortTransaction(); else doc->commitTransaction();
        std::this_thread::sleep_for(2ms);
    }
    auto r = App::AgentTurnGuard::end(*doc, false, 20s);
    EXPECT_FALSE(r.refused);
    EXPECT_EQ(doc->getObjects().size(), 2u);
}

// Same as the first two, no guard: plain transactions only (baseline for TSAN reports).
TEST_F(VStress, PlainBaselineNestAbortWhileWorkerWrites)
{
    App::g_started = false;
    doc->openTransaction("outer");
    w->touch();
    App::GetApplication().queueRecomputeRequest(App::RecomputeRequest::fromDocumentObject(*w));
    for (int i = 0; i < 2000 && !App::g_started; ++i) std::this_thread::sleep_for(1ms);
    for (int i = 0; i < 60; ++i) {
        doc->openTransaction("n");
        a->Integer.setValue(100 + i);
        if (i % 2) doc->abortTransaction(); else doc->commitTransaction();
        std::this_thread::sleep_for(2ms);
    }
    App::AutoTransaction::waitForRecompute(name, 20s);
    doc->commitTransaction();
}
TEST_F(VStress, PlainBaselineRemoveWhileWorkerWrites)
{
    App::g_started = false;
    doc->openTransaction("outer");
    w->touch();
    App::GetApplication().queueRecomputeRequest(App::RecomputeRequest::fromDocumentObject(*w));
    for (int i = 0; i < 2000 && !App::g_started; ++i) std::this_thread::sleep_for(1ms);
    for (int i = 0; i < 40; ++i) {
        doc->openTransaction("n");
        auto* o = doc->addObject("App::FeatureTest", "T");
        doc->removeObject(o->getNameInDocument());
        if (i % 2) doc->abortTransaction(); else doc->commitTransaction();
        std::this_thread::sleep_for(2ms);
    }
    App::AutoTransaction::waitForRecompute(name, 20s);
    doc->commitTransaction();
}
