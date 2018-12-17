#ifndef SETTINGS_H
#define SETTINGS_H

#include <QSettings>

#define APPLICATION_NAME "vmGalva"

#define SETTINGS_EXT ".conf"
#define SETTINGS_DIR "/"
#define SETTINGS_LINE_FILE "line"
#define SETTINGS_LINE_PATH SETTINGS_DIR SETTINGS_LINE_FILE SETTINGS_EXT

#define SETTINGS_MANIF_DIR "manif/"
#define SETTINGS_MANIF_PATH SETTINGS_DIR SETTINGS_MANIF_DIR

#define SETTINGS_SAVE_FILE "save.conf"


class Settings
{
public:
	static QString fullPath(QString subPath);
	static bool remove(QString path);
};


#define LineSettingsPath Settings::fullPath(SETTINGS_LINE_PATH)
#define ManifSettingsPath Settings::fullPath(SETTINGS_MANIF_PATH)

#define LineSettings(__var_name__) QSettings __var_name__(LineSettingsPath, QSettings::IniFormat)
#define ManifSettings(__var_name__, __mainf_name__) QSettings __var_name__(ManifSettingsPath + "/" + __mainf_name__ + SETTINGS_EXT, QSettings::IniFormat)
#define SaveSettings(__var_name__) QSettings __var_name__(SETTINGS_SAVE_FILE, QSettings::IniFormat)



#endif // SETTINGS_H
