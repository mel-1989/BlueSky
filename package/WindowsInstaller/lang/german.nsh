/*
BlueSky Installer Language File
Language: German
Author: Uwe Stöhr
*/

!insertmacro LANGFILE_EXT "German"

${LangFileString} TEXT_INSTALL_CURRENTUSER "(Installiert für den aktuellen Benutzer)"

${LangFileString} TEXT_WELCOME "Dieser Assistent wird Sie durch die Installation von $(^NameDA) begleiten.$\r$\n\
				$\r$\n\
				$_CLICK"

${LangFileString} TEXT_FINISH_WEBSITE "Besuchen Sie freecad.org für aktuelle Neuigkeiten"

${LangFileString} SecFileAssocTitle "Dateizuordnungen"
${LangFileString} SecDesktopTitle "Desktopsymbol"

${LangFileString} SecCoreDescription "Das Programm BlueSky."
${LangFileString} SecFileAssocDescription "Vernüpfung zwischen BlueSky und der .FCStd Dateiendung."
${LangFileString} SecDesktopDescription "Verknüpfung zu BlueSky auf dem Desktop."

${LangFileString} AlreadyInstalled "BlueSky ${APP_SERIES_KEY2} ist bereits installiert!$\r$\n\
				Wollen Sie BlueSky dennoch über die bestehende Version installieren?"
${LangFileString} NewerInstalled "Sie versuchen eine Vesion von BlueSky zu installieren, die älter als die derzeit installierte ist.$\r$\n\
				  Wenn Sie das wirklich wollen, müssen Sie erst das existierende BlueSky $OldVersionNumber deinstallieren."

${LangFileString} FinishPageRun "BlueSky starten"

${LangFileString} UnNotInRegistryLabel "Kann BlueSky nicht in der Registry finden.$\r$\n\
					Desktopsymbole und Einträge im Startmenü können nicht entfernt werden."
${LangFileString} UnInstallRunning "Sie müssen BlueSky zuerst beenden!"
${LangFileString} UnNotAdminLabel "Sie benötigen Administratorrechte um BlueSky zu deinstallieren!"
${LangFileString} UnReallyRemoveLabel "Sind Sie sicher, dass sie BlueSky und all seine Komponenten deinstallieren möchten?"
${LangFileString} UnFreeCADPreferencesTitle 'BlueSkys Benutzereinstellungen'

${LangFileString} SecUnPreferencesDescription 'Löscht BlueSkys Benutzereinstellungen$\r$\n\
						(Ordner $\"$AppPre\username\$\r$\n\
						$AppSuff\$\r$\n\
						${APP_DIR_USERDATA}$\")$\r$\n\
						für Sie oder für alle Benutzer (wenn Sie Admin sind).'
${LangFileString} DialogUnPreferences 'Sie haben ausgewählt, die BlueSky-Benutzereinstellungen zu löschen.$\r$\n\
						Dies wird auch alle installierten BlueSky-Addons löschen.$\r$\n\
						Sind Sie damit einverstanden?'
${LangFileString} SecUnProgramFilesDescription "Deinstalliert BlueSky und all seine Komponenten."
