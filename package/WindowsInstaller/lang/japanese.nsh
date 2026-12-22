/*
BlueSky Installer Language File
Language: Japanese
*/

!insertmacro LANGFILE_EXT "Japanese"

${LangFileString} TEXT_INSTALL_CURRENTUSER "(現ユーザー用に導入を行う)"

${LangFileString} TEXT_WELCOME "このウィザードが、あなたの$(^NameDA)導入作業中のご案内をします。$\r$\n\
				$\r$\n\
				$_CLICK"

${LangFileString} TEXT_FINISH_WEBSITE "freecad.orgを開いて最新ニュースやサポート、ヒントなどを入手する"

${LangFileString} SecFileAssocTitle "ファイル関連付け"
${LangFileString} SecDesktopTitle "デスクトップ・アイコン"

${LangFileString} SecCoreDescription "BlueSkyのファイル。"
${LangFileString} SecFileAssocDescription "拡張子が.FCStdのファイルは自動的にBlueSkyで開かれる。"
${LangFileString} SecDesktopDescription "デスクトップ上のBlueSkyアイコン"

${LangFileString} AlreadyInstalled "BlueSky${APP_SERIES_KEY2}は既に導入済みです！$\r$\n\
				これらを承知の上で、既存のBlueSkyを上書きしますか？"
${LangFileString} NewerInstalled "あなたは、既に導入済みのBlueSkyよりも古い版を導入しようとしています。$\r$\n\
				  本当にそうしたいのであれば、既存の BlueSky $OldVersionNumber をまず導入解除してください。"

${LangFileString} FinishPageRun "BlueSkyを起動する"

${LangFileString} UnNotInRegistryLabel "レジストリにBlueSkyが見当たりません。$\r$\n\
					デスクトップとスタートメニューのショートカットは削除されません。"
${LangFileString} UnInstallRunning "まずBlueSkyを閉じてください！"
${LangFileString} UnNotAdminLabel "BlueSkyの導入解除を行うには、管理者権限を持っていなくてはなりません！"
${LangFileString} UnReallyRemoveLabel "本当に、BlueSkyとすべての附属コンポーネントを削除してしまう積もりですか？"
${LangFileString} UnFreeCADPreferencesTitle 'BlueSkyのユーザー設定'

${LangFileString} SecUnPreferencesDescription 'ユーザー共通のBlueSkyの設定フォルダ$\r$\n\
						$\"$AppPre\username\$\r$\n\
						$AppSuff\$\r$\n\
						${APP_DIR_USERDATA}$\")$\r$\n\
						を削除します。'
${LangFileString} SecUnProgramFilesDescription "BlueSkyとすべての附属コンポーネントの導入解除を行います。"
