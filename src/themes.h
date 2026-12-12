#pragma once

#include <filesystem>
#include <string>
#include <QSettings>
#include <QString>
#include <vector>

struct theme_details {
    QString name;

    QString hyprland_color_path;
    QString hyprpaper_path;

    QString wallpaper_path;

    QString waybar_config_path;
    QString waybar_style_path;

    QString icon_path;
    QString previews_path;
};

class Themes
{
private:
    std::filesystem::path themes_dir = "/themes/all/";
    std::filesystem::path active_theme = "/themes/active/";

    void set_theme();
    theme_details get_details(const std::string& name);

public:
    void set_active_theme(const std::string name);
    std::vector<theme_details> get_all_themes();
    theme_details get_active_theme();

};