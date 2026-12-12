#pragma once

#include <QMainWindow>
#include "themes.h"

class QLabel;
class QVBoxLayout;
class QAction;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Themes theme_manager;

    QLabel *activeThemeIcon;
    QLabel *activeThemeName;
    QVBoxLayout *themesLayout;

    QAction *themesAction;
    QAction *createThemeAction;

    void loadThemes();
    void loadActiveTheme();
};