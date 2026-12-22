/*
BlueSky Installer Language File
Language: Russian
*/

!insertmacro LANGFILE_EXT "Russian"

${LangFileString} TEXT_INSTALL_CURRENTUSER "(Установлено для текущего пользователя)"

${LangFileString} TEXT_WELCOME "Этот мастер проведет вас через процесс установки $(^NameDA). $\r$\n\
				$\r$\n\
				$_CLICK"

${LangFileString} TEXT_FINISH_WEBSITE "Перейти на freecad.org за новостями, поддержкой и советами"

${LangFileString} SecFileAssocTitle "Ассоциации файлов"
${LangFileString} SecDesktopTitle "Значок на рабочем столе"

${LangFileString} SecCoreDescription "Файлы BlueSky."
${LangFileString} SecFileAssocDescription "Файлы с расширением .FCStd будут автоматически открываться в BlueSky."
${LangFileString} SecDesktopDescription "Значок BlueSky на рабочем столе."

${LangFileString} AlreadyInstalled "BlueSky ${APP_SERIES_KEY2} уже установлен!$\r$\n\
				Вы все равно хотите установить BlueSky поверх существующей версии?"
${LangFileString} NewerInstalled "Вы пытаетесь установить более старую версию BlueSky, чем уже установленная.$\r$\n\
				  Если вы действительно хотите этого, то сначала необходимо удалить существующий BlueSky $OldVersionNumber."

${LangFileString} FinishPageRun "Запустить BlueSky"

${LangFileString} UnNotInRegistryLabel "Не удалось найти BlueSky в реестре.$\r$\n\
					Ярлыки на рабочем столе и в меню Пуск не будут удалены."
${LangFileString} UnInstallRunning "Вы должны сначала закрыть BlueSky!"
${LangFileString} UnNotAdminLabel "Необходимо иметь права администратора для удаления BlueSky!"
${LangFileString} UnReallyRemoveLabel "Вы действительно хотите полностью удалить BlueSky и все его компоненты?"
${LangFileString} UnFreeCADPreferencesTitle 'Пользовательские настройки BlueSky'

${LangFileString} SecUnPreferencesDescription 'Удалить настройки BlueSky$\r$\n\
						(каталог $\"$AppPre\username\$\r$\n\
						$AppSuff\$\r$\n\
						${APP_DIR_USERDATA}$\")$\r$\n\
						для вас или для всех пользователей (если вы администратор).'
${LangFileString} SecUnProgramFilesDescription "Удалить BlueSky и все его компоненты."
