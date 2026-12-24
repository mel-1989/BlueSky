/*
BlueSky Installer Language File
Language: Swedish
*/

!insertmacro LANGFILE_EXT "Swedish"

${LangFileString} TEXT_INSTALL_CURRENTUSER "(Installerad för aktuell användare)"

${LangFileString} TEXT_WELCOME "Denna guide tar dig igenom installationen av $(^NameDA), $\r$\n\
				$\r$\n\
				$_CLICK"

${LangFileString} TEXT_FINISH_WEBSITE "Besök freecad.org för de senaste nyheterna, support och tips"

${LangFileString} SecFileAssocTitle "Filassociationer"
${LangFileString} SecDesktopTitle "Skrivbordsikon"

${LangFileString} SecCoreDescription "BlueSky-filerna."
${LangFileString} SecFileAssocDescription "Filer med ändelsen .FCStd kommer att automatiskt öppnas i BlueSky."
${LangFileString} SecDesktopDescription "En BlueSky-ikon på skrivbordet."

${LangFileString} AlreadyInstalled "BlueSky ${APP_SERIES_KEY2} är redan installerad!$\r$\n\
				Vill du ändå installera BlueSky över den nuvarande versionen?"
${LangFileString} NewerInstalled "Du försöker att installera en äldre version av BlueSky än vad du har installerad.$\r$\n\
				  Om du verkligen vill detta måste du avinstallera den befintliga BlueSky $OldVersionNumber innan."

${LangFileString} FinishPageRun "Kör BlueSky"

${LangFileString} UnNotInRegistryLabel "Kan inte hitta BlueSky i registret.$\r$\n\
					Genvägar på skrivbordet och i startmenyn kommer inte att tas bort."
${LangFileString} UnInstallRunning "Du måste stänga BlueSky först!"
${LangFileString} UnNotAdminLabel "Du måste ha administratörsbehörighet för att avinstallera BlueSky!"
${LangFileString} UnReallyRemoveLabel "Är du säker på att du verkligen vill fullständigt ta bort BlueSky och alla dess komponenter?"
${LangFileString} UnFreeCADPreferencesTitle 'BlueSky-användarinställningar'

${LangFileString} SecUnPreferencesDescription 'Raderar BlueSky-konfiguration$\r$\n\
						(katalog $\"$AppPre\username\$\r$\n\
						$AppSuff\$\r$\n\
						${APP_DIR_USERDATA}$\")$\r$\n\
						för dig eller för alla användare (om du är admin).'
${LangFileString} SecUnProgramFilesDescription "Avinstallera BlueSky och alla dess komponenter."
