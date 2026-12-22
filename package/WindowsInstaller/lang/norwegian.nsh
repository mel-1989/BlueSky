/*
BlueSky Installer Language File
Language: Norwegian
*/

!insertmacro LANGFILE_EXT "Norwegian"

${LangFileString} TEXT_INSTALL_CURRENTUSER "(Installer for denne brukeren)"

${LangFileString} TEXT_WELCOME "Denne veiviseren installerer $(^NameDA) på datamaskinen din.$\r$\n\
				$\r$\n\
				$_CLICK"

${LangFileString} TEXT_FINISH_WEBSITE "Besøk freecad.org for de seneste nyhetene, hjelp og støtte"

${LangFileString} SecFileAssocTitle "Fil-assosiasjoner"
${LangFileString} SecDesktopTitle "Skrivebordsikon"

${LangFileString} SecCoreDescription "BlueSky-filene."
${LangFileString} SecFileAssocDescription "Filer med endelsen .FCStd åpnes automatisk i BlueSky."
${LangFileString} SecDesktopDescription "Et BlueSky-ikon på skrivebordet."

${LangFileString} AlreadyInstalled "BlueSky ${APP_SERIES_KEY2} er allerede installert!$\r$\n\
				Vil du likevel installere BlueSky over den eksisterende versjonen?"
${LangFileString} NewerInstalled "Du prøver å installere en eldre versjon av BlueSky enn den du har installert fra før.$\r$\n\
				  Dersom du ønsker dette må du avinstallere BlueSky $OldVersionNumber først."

${LangFileString} FinishPageRun "Start BlueSky"

${LangFileString} UnNotInRegistryLabel "Fant ikke BlueSky i registeret.$\r$\n\
					Snarveier på skrivebordet og i startmenyen fjernes ikke."
${LangFileString} UnInstallRunning "Du må avslutte BlueSky først!"
${LangFileString} UnNotAdminLabel "Du må ha administratorrettigheter for å fjerne BlueSky!"
${LangFileString} UnReallyRemoveLabel "Er du sikker på at du vil fjerne BlueSky og alle tilhørende komponenter?"
${LangFileString} UnFreeCADPreferencesTitle 'BlueSky sine bruker innstillinger'

${LangFileString} SecUnPreferencesDescription 'Sletter BlueSky sine konfigurasjonsmapper$\r$\n\
						$\"$AppPre\username\$\r$\n\
						$AppSuff\$\r$\n\
						${APP_DIR_USERDATA}$\")$\r$\n\
						for alle brukere.'
${LangFileString} SecUnProgramFilesDescription "Avinstallerer BlueSky og alle delkomponenter."
