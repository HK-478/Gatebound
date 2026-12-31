//
// Created by Sharo on 25.12.2026.
//

#include "shipselectwidget.h"

#include "core/config/GameConfig.h"
#include "core/ships/player/Asgard.h"
#include "core/ships/player/Katana.h"
#include "core/ships/player/Syn.h"

#include "ui_shipselectwidget.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QLabel>
#include <QListView>
#include <QPixmap>
#include <QPushButton>
#include <QStringList>
#include <QStringListModel>


// =========================================================================
// 1. CONSTRUCTOR (Setup Background, Header, Ship Previews & Connections)
// =========================================================================
ShipSelectWidget::ShipSelectWidget(QWidget* parent) :
    QWidget(parent), ui(new Ui::ShipSelectWidget)
{
    ui->setupUi(this);

    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(
        "#ShipSelectWidget { border-image: url(:/backgrounds/bg_ship_select.png) 0 0 0 0 stretch stretch; }"
    );

    // Top screen title & active pilot callsign banner (above the 3 ship cards)
    lblHeader = new QLabel("SELECT YOUR VESSEL", this);
    lblHeader->setGeometry(98, 28, 1083, 40);
    lblHeader->setAlignment(Qt::AlignCenter);
    lblHeader->setStyleSheet(
        "color: #7eeeff;"
        "font-family: 'Consolas', 'Courier New', monospace;"
        "font-size: 26px;"
        "font-weight: bold;"
        "letter-spacing: 3px;"
        "background: transparent;"
    );

    lblPilotBanner = new QLabel("PILOT CALLSIGN: COMMANDER  //  CHOOSE YOUR TERRAN DEPLOYMENT CLASS", this);
    lblPilotBanner->setGeometry(98, 72, 1083, 28);
    lblPilotBanner->setAlignment(Qt::AlignCenter);
    lblPilotBanner->setStyleSheet(
        "color: #d8ecff;"
        "font-family: 'Consolas', 'Courier New', monospace;"
        "font-size: 13px;"
        "background: transparent;"
    );

    // Create temporary core Ship instances on the stack purely for reading their live stats
    // and sprite paths (Single Source of Truth — no hardcoded stats in the UI).
    Katana katana;
    Syn syn;
    Asgard asgard;

    setupShipCard(
        ui->frameKatana,
        ui->gvKatana,
        ui->lvKatana,
        katana,
        "M-Class Corvette (Interceptor)",
        QString("Point Defense -%1 DMG/Hit").arg(katana.getPointDefence())
    );

    setupShipCard(
        ui->frameSyn,
        ui->gvSyn,
        ui->lvSyn,
        syn,
        "L-Class Destroyer (Heavy Firepower)",
        QString("Gatling Barrage %1 (+1 Hit / %2 Stacks)")
            .arg(syn.getGatlingBarrage())
            .arg(GameConfig::combat().gatlingStacksPerHit)
    );

    setupShipCard(
        ui->frameAsgard,
        ui->gvAsgard,
        ui->lvAsgard,
        asgard,
        "XL-Class Battleship (Dreadnought)",
        QString("Shield Boost +%1/Turn").arg(asgard.getShieldBoost())
    );

    ui->pbtnBack->setText(tr("Back"));
    ui->pbtnSelectKatana->setText(tr("Select Katana"));
    ui->pbtnSelectSyn->setText(tr("Select Syn"));
    ui->pbtnSelectAsgard->setText(tr("Select Asgard"));

    connect(ui->pbtnBack, &QPushButton::clicked, this, &ShipSelectWidget::backClicked);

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

void ShipSelectWidget::setPilotName(const QString& pilotName)
{
    const QString clean = pilotName.trimmed().isEmpty() ? QString("Commander") : pilotName.trimmed();
    if (lblPilotBanner)
    {
        lblPilotBanner->setText(
            QString("PILOT CALLSIGN: %1  //  CHOOSE YOUR TERRAN DEPLOYMENT CLASS").arg(clean.toUpper())
        );
    }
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
    frame->setFrameShape(QFrame::NoFrame);
    frame->setStyleSheet(
        QString("#%1 { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; background: transparent; }")
            .arg(frame->objectName())
    );

    // --- B. Load and render the ship's 8-bit sprite inside QGraphicsView ---
    auto* scene = new QGraphicsScene(view);

    const QString spriteResource = ":/ships/" + QString::fromStdString(ship.getSpritePath());
    QPixmap pixmap(spriteResource);
    if (!pixmap.isNull())
    {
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

    auto* model = new QStringListModel(stats, listView);
    listView->setModel(model);

    listView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    listView->setSelectionMode(QAbstractItemView::NoSelection);
    listView->setFocusPolicy(Qt::NoFocus);
    listView->setWordWrap(true);
    listView->setFrameShape(QFrame::NoFrame);
    listView->setStyleSheet(
        "QListView {"
        "    background: rgba(8, 13, 26, 175);"
        "    color: #d8ecff;"
        "    font-family: 'Consolas', 'Courier New', monospace;"
        "    font-size: 12px;"
        "    padding: 5px;"
        "    border: 1px solid #2a5478;"
        "}"
        "QListView::item {"
        "    padding: 2px 3px;"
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
