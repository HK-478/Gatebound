//
// Created by Sharo on 25.12.2026.
//

#include "shipselectwidget.h"

#include "core/ships/player/Asgard.h"
#include "core/ships/player/Katana.h"
#include "core/ships/player/Syn.h"

#include "ui_shipselectwidget.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QListView>
#include <QPixmap>
#include <QPushButton>
#include <QStringList>
#include <QStringListModel>


// =========================================================================
// 1. CONSTRUCTOR (Setup Background, Ship Previews & Button Connections)
// =========================================================================
ShipSelectWidget::ShipSelectWidget(QWidget* parent) :
    QWidget(parent), ui(new Ui::ShipSelectWidget)
{
    // Build all widgets designed in shipselectwidget.ui
    ui->setupUi(this);

    // WA_StyledBackground tells Qt to actually paint QSS backgrounds on custom QWidget subclasses.
    // Scoping with #ShipSelectWidget ensures the background does not leak onto child widgets.
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(
        "#ShipSelectWidget { border-image: url(:/backgrounds/bg_ship_select.png) 0 0 0 0 stretch stretch; }"
    );

    // Create temporary core Ship instances on the stack purely for reading their real stats
    // and sprite paths (Single Source of Truth — no hardcoded stats in the UI).
    Katana katana;
    Syn syn;
    Asgard asgard;

    // Populate all three ship cards using the shared helper method
    setupShipCard(
        ui->frameKatana,
        ui->gvKatana,
        ui->lvKatana,
        katana,
        "M-Class Corvette (Interceptor)",
        QString("Point Defense: %1").arg(katana.getPoinDefence())
    );

    setupShipCard(
        ui->frameSyn,
        ui->gvSyn,
        ui->lvSyn,
        syn,
        "L-Class Destroyer (Heavy Firepower)",
        QString("Gatling Barrage: %1").arg(syn.getGatlingBarage())
    );

    setupShipCard(
        ui->frameAsgard,
        ui->gvAsgard,
        ui->lvAsgard,
        asgard,
        "XL-Class Battleship (Dreadnought)",
        QString("Shield Boost: %1").arg(asgard.getShieldBoost())
    );

    // Set button labels
    ui->pbtnBack->setText(tr("Back"));
    ui->pbtnSelectKatana->setText(tr("Select Katana"));
    ui->pbtnSelectSyn->setText(tr("Select Syn"));
    ui->pbtnSelectAsgard->setText(tr("Select Asgard"));

    // Forward "Back" button click directly to this widget's backClicked() signal
    connect(ui->pbtnBack, &QPushButton::clicked, this, &ShipSelectWidget::backClicked);

    // Use small lambdas so each "Select" button emits shipSelected(...) with its specific ShipType.
    // MainWindow listens to this signal, creates a fresh Ship instance, and switches to BattleWidget.
    connect(ui->pbtnSelectKatana, &QPushButton::clicked, this, [this] {
        emit shipSelected(ShipType::Katana);
    });
    connect(ui->pbtnSelectSyn, &QPushButton::clicked, this, [this] {
        emit shipSelected(ShipType::Syn);
    });
    connect(ui->pbtnSelectAsgard, &QPushButton::clicked, this, [this] {
        emit shipSelected(ShipType::Asgard);
    });
}

// =========================================================================
// 2. SHIP CARD BUILDER (Frame Styling, 8-Bit Sprite Scene & Stat List)
// =========================================================================
void ShipSelectWidget::setupShipCard(QFrame* frame,
                                     QGraphicsView* view,
                                     QListView* listView,
                                     const Ship& ship,
                                     const QString& shipClass,
                                     const QString& specialInfo)
{
    // --- A. Style the outer QFrame with our 8-bit sci-fi panel asset ---
    // "16 16 16 16" is 9-slice border sizing: corners stay crisp while edges stretch.
    frame->setFrameShape(QFrame::NoFrame);
    frame->setStyleSheet(
        QString("#%1 { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; background: transparent; }")
            .arg(frame->objectName())
    );

    // --- B. Load and render the ship's 8-bit sprite inside QGraphicsView ---
    // Passing "view" as parent ensures Qt deletes the QGraphicsScene automatically when the view is destroyed.
    auto* scene = new QGraphicsScene(view);

    // Combine QRC prefix ":/ships/" with the filename returned by ship.getSpritePath() (e.g. "katana.png")
    const QString spriteResource = ":/ships/" + QString::fromStdString(ship.getSpritePath());
    QPixmap pixmap(spriteResource);
    if (!pixmap.isNull())
    {
        // Qt::FastTransformation uses nearest-neighbor scaling so 8-bit pixels stay razor-sharp (never blurry)
        QPixmap scaled = pixmap.scaled(
            view->width() - 12,
            view->height() - 12,
            Qt::KeepAspectRatio,
            Qt::FastTransformation
        );
        auto* item = scene->addPixmap(scaled);
        item->setTransformationMode(Qt::FastTransformation);
        scene->setSceneRect(scaled.rect());
    }

    // Attach the scene to the view and disable scrollbars, borders, and mouse dragging
    view->setScene(scene);
    view->setAlignment(Qt::AlignCenter);
    view->setFrameShape(QFrame::NoFrame);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setInteractive(false);
    view->setStyleSheet("background: transparent; border: none;");

    // --- C. Populate the QListView with live stats from the core Ship object ---
    const QStringList stats = {
        QString("SHIP:    %1").arg(QString::fromStdString(ship.getName())),
        QString("CLASS:   %1").arg(shipClass),
        QString("HULL:    %1 / %2").arg(ship.getHull()).arg(ship.getMaxHull()),
        QString("ENERGY:  %1 / Turn").arg(ship.getEnergy()),
        QString("EVASION: %1%").arg(ship.getEvasion()),
        QString("SPECIAL: %1").arg(specialInfo)
    };

    // QListView uses Qt's Model/View pattern: QStringListModel stores the text lines and feeds them to the view.
    // Passing "listView" as parent delegates memory cleanup to Qt's parent-child object tree.
    auto* model = new QStringListModel(stats, listView);
    listView->setModel(model);

    // Make the stat box purely read-only (no editing, no selection highlight, no focus outline)
    listView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    listView->setSelectionMode(QAbstractItemView::NoSelection);
    listView->setFocusPolicy(Qt::NoFocus);
    listView->setFrameShape(QFrame::NoFrame);
    listView->setStyleSheet(
        "QListView {"
        "    background: rgba(8, 13, 26, 175);"
        "    color: #d8ecff;"
        "    font-family: 'Consolas', 'Courier New', monospace;"
        "    font-size: 13px;"
        "    padding: 6px;"
        "    border: 1px solid #2a5478;"
        "}"
        "QListView::item {"
        "    padding: 2px 4px;"
        "}"
    );
}

// =========================================================================
// 3. DESTRUCTOR
// =========================================================================
ShipSelectWidget::~ShipSelectWidget()
{
    delete ui;
}
