/*
BlueSky Installer Language File
Language: Hungarian
*/

!insertmacro LANGFILE_EXT "Hungarian"

${LangFileString} TEXT_INSTALL_CURRENTUSER "(Telepítve az aktuális felhasználónak)"

${LangFileString} TEXT_WELCOME "A varázsló segítségével tudja telepíteni a $(^NameDA)-et.$\r$\n\
				$\r$\n\
				$_CLICK"

${LangFileString} TEXT_FINISH_WEBSITE "Látogasson el a freecad.org oldalra az aktuális hírekért, támogatásért és tippekért"

${LangFileString} SecFileAssocTitle "Fájltársítások"
${LangFileString} SecDesktopTitle "Parancsikon Asztalra"

${LangFileString} SecCoreDescription "A BlueSky futtatásához szükséges fájlok."
${LangFileString} SecFileAssocDescription "A .FCStd kiterjesztéssel rendelkező fájlok megnyitása automatikusan a BlueSky-el történjen."
${LangFileString} SecDesktopDescription "BlueSky-ikon elhelyezése az Asztalon."

${LangFileString} AlreadyInstalled "A BlueSky ${APP_SERIES_KEY2} már teleptve van!$\r$\n\
				Dou you nevertheles want to install BlueSky over the existing version?"
${LangFileString} NewerInstalled "A jelenleg telepítettnél régebbi BlueSky verziót próbál telepíteni.$\r$\n\
				  Ha valóban ezt akarja, először el kell távolítania a meglévő BlueSky $OldVersionNumber változatot."

${LangFileString} FinishPageRun "BlueSky indítása"

${LangFileString} UnNotInRegistryLabel "Nem találom a BlueSky-et a regisztriben.$\r$\n\
					Az Asztalon és a Start Menüben található parancsikonok nem lesznek eltávolítva!."
${LangFileString} UnInstallRunning "Először be kell zárnia a BlueSky-et!"
${LangFileString} UnNotAdminLabel "A BlueSky eltávolításhoz rendszergazdai jogokkal kell rendelkeznie!"
${LangFileString} UnReallyRemoveLabel "Biztosan abban, hogy el akarja távolítani a BlueSky-t, minden tartozékával együtt?"
${LangFileString} UnFreeCADPreferencesTitle 'BlueSky felhasználói beállítások'

${LangFileString} SecUnPreferencesDescription 'A  BlueSky beállítások mappa törlése$\r$\n\
						$\"$AppPre\username\$\r$\n\
						$AppSuff\$\r$\n\
						${APP_DIR_USERDATA}$\")$\r$\n\
						minden felhasználónál.'
${LangFileString} SecUnProgramFilesDescription "A BlueSky és minden komponensének eltávolítása."
