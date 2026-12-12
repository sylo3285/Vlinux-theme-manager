#include "themes.h"
#include <fstream>

namespace fs = std::filesystem;

void Themes::set_active_theme(const std::string name)
{
    //copy all the theme files from /themes/all/{name}
    //to /themes/active
    fs::path source = themes_dir/ name;
    fs::path destination = active_theme;
    try {
        // Create active directory if it doesn't exist
        fs::create_directories(destination);

        // Delete everything INSIDE active/
        // but keep active/ itself
        for (const auto& entry : fs::directory_iterator(destination)) {
            fs::remove_all(entry.path());
        }

        // Copy source contents into active/
        fs::copy(
            source,
            destination,
            fs::copy_options::recursive |
            fs::copy_options::overwrite_existing
        );

        std::string success = "Theme copied successfully\n";
    }
    catch (const fs::filesystem_error& e) {
        std::string error ="Error occoured";
    } 
}

theme_details Themes::get_details(const std::string& name)
{
    fs::path theme_dir = themes_dir / name;
    fs::path config_path = theme_dir / "theme.conf";

    theme_details details;

    QSettings settings(
        QString::fromStdString(config_path.string()),
        QSettings::IniFormat
    );

    details.name = QString::fromStdString(name);

    auto get_full_path = [&](const QString& key) -> QString {
        QString relative_path = settings.value(key).toString();

        fs::path full_path =
            theme_dir / relative_path.toStdString();

        return QString::fromStdString(
            full_path.lexically_normal().string()
        );
    };
    details.name = settings.value("THEME/name").toString();

    details.hyprland_color_path = get_full_path("HYPRLAND/hyprland_colors");

    details.hyprpaper_path = get_full_path("HYPRLAND/hyprpaper");

    details.waybar_config_path = get_full_path("WAYBAR/waybar_config");

    details.waybar_style_path = get_full_path("WAYBAR/waybar_style");

    details.wallpaper_path = get_full_path("WALLPAPERS/wallpapers");

    details.icon_path = QString::fromStdString(
        (theme_dir / "resources/icon.png").string()
    );

    details.previews_path = QString::fromStdString(
            (theme_dir / "resources/previews").string()
        );
    return details;
}

std::vector<theme_details> Themes::get_all_themes()
{
    std::vector<theme_details> all_themes;

    for (const auto& entry :
        fs::directory_iterator(themes_dir))
    {
        if (entry.is_directory()) {
            std::string name = entry.path().filename().string();

            all_themes.push_back(
                get_details(name)
            );
        }
    }

    return all_themes;
}

theme_details Themes::get_active_theme()
{
    fs::path config_path =
        active_theme / "theme.conf";

    theme_details details;

    QSettings settings(
        QString::fromStdString(config_path.string()),
        QSettings::IniFormat
    );

    auto get_full_path = [&](const QString& key) -> QString {
        QString relative_path = settings.value(key).toString();

        fs::path full_path =
            active_theme / relative_path.toStdString();

        return QString::fromStdString(
            full_path.lexically_normal().string()
        );
    };

    details.name = settings.value(
        "THEME/name"
    ).toString();

    details.hyprland_color_path =
        get_full_path("HYPRLAND/hyprland_colors");

    details.hyprpaper_path =
        get_full_path("HYPRLAND/hyprpaper");

    details.waybar_config_path =
        get_full_path("WAYBAR/waybar_config");

    details.waybar_style_path =
        get_full_path("WAYBAR/waybar_style");

    details.wallpaper_path =
        get_full_path("WALLPAPERS/wallpapers");

    return details;
}