#include "mainwindow.h"

#include <QToolBar>
#include <QAction>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QPixmap>
#include <QIcon>
#include <QPushButton>

#include "themes.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QToolBar *toolbar = new QToolBar(this);
    toolbar->setMovable(false);
    addToolBar(Qt::LeftToolBarArea, toolbar);

    themesAction = toolbar->addAction("Themes");
    createThemeAction = toolbar->addAction("Create Theme");

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    QLabel *activeTitle = new QLabel("ACTIVE THEME");
    activeTitle->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(activeTitle);

    activeThemeIcon = new QLabel;
    activeThemeIcon->setFixedSize(100, 100);
    activeThemeIcon->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(activeThemeIcon, 0, Qt::AlignCenter);

    activeThemeName = new QLabel("No active theme");
    activeThemeName->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(activeThemeName);

    QFrame *line = new QFrame;
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    mainLayout->addWidget(line);

    QLabel *availableTitle = new QLabel("AVAILABLE THEMES");
    availableTitle->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(availableTitle);

    themesLayout = new QVBoxLayout;
    mainLayout->addLayout(themesLayout);
    mainLayout->addStretch();

    loadActiveTheme();
    loadThemes();
}

MainWindow::~MainWindow() = default;

void MainWindow::loadActiveTheme()
{
    theme_details active = theme_manager.get_active_theme();
    activeThemeName->setText(active.name);

    QPixmap icon(active.icon_path);

    if (!icon.isNull()) {
        activeThemeIcon->setPixmap(
            icon.scaled(
                100,
                100,
                Qt::KeepAspectRatio,
                Qt::SmoothTransformation
            )
        );
    }
}

void MainWindow::loadThemes()
{
    std::vector<theme_details> allThemes =
        theme_manager.get_all_themes();

    for (const theme_details& theme : allThemes) {
        QPushButton *themeButton = new QPushButton;
        themeButton->setText(theme.name);

        QPixmap icon(theme.icon_path);

        if (!icon.isNull()) {
            themeButton->setIcon(QIcon(icon));
            themeButton->setIconSize(QSize(48, 48));
        }

        themeButton->setMinimumHeight(60);
        themesLayout->addWidget(themeButton);
    }
}