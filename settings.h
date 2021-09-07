#ifndef SETTINGS_H
#define SETTINGS_H

#include <QSettings>

#define APPLICATION_NAME "vmGalva"

#define SETTINGS_EXT ".conf"
#define SETTINGS_DIR "vmgalva/"
#define SETTINGS_LINE_FILE "line"
#define SETTINGS_LINE_FULL_NAME SETTINGS_LINE_FILE SETTINGS_EXT

#define SETTINGS_LINE_PATH SETTINGS_DIR SETTINGS_LINE_FILE SETTINGS_EXT

#define SETTINGS_RECIPES_DIR "recipes/"
#define SETTINGS_RECIPES_PATH SETTINGS_DIR SETTINGS_RECIPES_DIR

#define SETTINGS_SAVE_FILE "save.conf"

class QComboBox;

class Settings
{
public:
    static QString fullDir();
	static QString fullPath(QString subPath);
	static bool remove(QString path);
    static bool makeCopy(QString path);
    static void updateList(QComboBox *ls);
};


#define LineSettingsPath Settings::fullPath(SETTINGS_LINE_PATH)
#define RecipesSettingsPath Settings::fullPath(SETTINGS_RECIPES_PATH)

#define LineSettings(__var_name__) QSettings __var_name__(LineSettingsPath, QSettings::IniFormat)
#define LineSettingsCopy Settings::makeCopy(SETTINGS_LINE_PATH)

#define RecipesSettings(__var_name__, __mainf_name__) QSettings __var_name__(RecipesSettingsPath + "/" + __mainf_name__ + SETTINGS_EXT, QSettings::IniFormat)
#define SaveSettings(__var_name__) QSettings __var_name__(SETTINGS_SAVE_FILE, QSettings::IniFormat)


#endif // SETTINGS_H
