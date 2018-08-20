#ifndef SETTINGS_H
#define SETTINGS_H

#include <QSettings>

#define APPLICATION_NAME "vmGalva"
#define APPLICATION_VERSION "1.0"

#define SETTINGS_EXT ".conf"
#define SETTINGS_DIR APPLICATION_NAME "/"
#define SETTINGS_LINE_FILE "line"
#define SETTINGS_LINE_PATH SETTINGS_DIR SETTINGS_LINE_FILE SETTINGS_EXT

#define SETTINGS_MANIF_DIR "manif/"
#define SETTINGS_MANIF_PATH SETTINGS_DIR SETTINGS_MANIF_DIR

#define LineSettings(__var_name__) QSettings __var_name__(SETTINGS_LINE_PATH, QSettings::IniFormat)
#define ManifSettings(__var_name__, __mainf_name__) QSettings __var_name__(SETTINGS_MANIF_PATH, QSettings::IniFormat)


class Settings
{
public:
	static QString fullPath(QString subPath);
	static bool remove(QString path);
};

#endif // SETTINGS_H
