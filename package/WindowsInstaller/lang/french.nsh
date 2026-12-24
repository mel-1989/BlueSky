/*
BlueSky Installer Language File
Language: French
*/

!insertmacro LANGFILE_EXT "French"

${LangFileString} TEXT_INSTALL_CURRENTUSER "(Installation pour l'utilisateur courant)"

${LangFileString} TEXT_WELCOME "Cet assistant va vous guider tout au long de l'installation de $(^NameDA).$\r$\n\
				$\r$\n\
				$_CLICK"

${LangFileString} TEXT_FINISH_WEBSITE "Consulter les dernières nouvelles, trucs et astuces sur le site freecad.org"

${LangFileString} SecFileAssocTitle "Associations de fichiers"
${LangFileString} SecDesktopTitle "Icône du bureau"

${LangFileString} SecCoreDescription "Les fichiers BlueSky"
${LangFileString} SecFileAssocDescription "Les fichiers de suffixe .FCStd seront automatiquement ouverts dans BlueSky."
${LangFileString} SecDesktopDescription "Une icône BlueSky sur le bureau."

${LangFileString} AlreadyInstalled "BlueSky ${APP_SERIES_KEY2} est déjà installé !$\r$\n\
				Voulez-vous néanmoins installer BlueSky par dessus la version existante ?"
${LangFileString} NewerInstalled "Vous essayez d$\'installer une version de BlueSky plus ancienne que celle qui est déjà installée.$\r$\n\
				  Si c$\'est ce qu vous voulez, vous devez d$\'abord désinstaller BlueSky $OldVersionNumber."

${LangFileString} FinishPageRun "Démarrer BlueSky"

${LangFileString} UnNotInRegistryLabel "BlueSky introuvable dans la base des registres.$\r$\n\
					Les raccourcis sur le bureau et dans le menu de démarrage ne seront pas supprimés."
${LangFileString} UnInstallRunning "Vous devez fermer BlueSky d$\'abord !"
${LangFileString} UnNotAdminLabel "Vous devez avoir les droits d$\'administration pour désinstaller BlueSky !"
${LangFileString} UnReallyRemoveLabel "Êtes vous sûr(e) de vouloir supprimer complètement BlueSky et tous ses composants ?"
${LangFileString} UnFreeCADPreferencesTitle 'Préférences utilisateurs de BlueSky'

${LangFileString} SecUnPreferencesDescription 'Supprime le répertoire de configuration de BlueSky$\r$\n\
						$\"$AppPre\username\$\r$\n\
						$AppSuff\$\r$\n\
						${APP_DIR_USERDATA}$\")$\r$\n\
						pour tous les utilisateurs.'
${LangFileString} DialogUnPreferences 'Vous avez choisi de supprimer le répertoire de configuration de BlueSkys.$\r$\n\
						Cela supprimera également tous les addons BlueSky installés.$\r$\n\
						Êtes-vous d$\'accord avec cela ?'
${LangFileString} SecUnProgramFilesDescription "Désinstaller BlueSky et tous ses composants."
