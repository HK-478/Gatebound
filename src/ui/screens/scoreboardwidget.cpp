//
// Created by hendrikkr on 26.12.2026.
//

#include "scoreboardwidget.h"
#include "ui_scoreboardwidget.h"

#include <QAbstractItemView>
#include <QColor>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QStandardPaths>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

#include <algorithm>

namespace
{
constexpr int kMaxStoredScores = 50;

bool compareScores(const ScoreEntry& a, const ScoreEntry& b)
{
    if (a.score != b.score) return a.score > b.score;
    if (a.victory != b.victory) return a.victory > b.victory;
    if (a.sectorReached != b.sectorReached) return a.sectorReached > b.sectorReached;
    if (a.turns != b.turns) return a.turns < b.turns;
    return a.timestamp > b.timestamp;
}
} // namespace

// =========================================================================
// 1. CONSTRUCTOR & DESTRUCTOR
// =========================================================================
ScoreBoardWidget::ScoreBoardWidget(QWidget* parent)
    : QWidget(parent), ui(new Ui::ScoreBoardWidget)
{
    ui->setupUi(this);

    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(
        "#ScoreBoardWidget { border-image: url(:/backgrounds/bg_scoreboard.png) 0 0 0 0 stretch stretch; }"
    );

    ui->pbtnBack->setText("Back");
    ui->pbtnBack->setFixedSize(140, 40);

    buildOverlayUi();
    refreshScores();

    connect(ui->pbtnBack, &QPushButton::clicked, this, &ScoreBoardWidget::backClicked);
}

ScoreBoardWidget::~ScoreBoardWidget()
{
    delete ui;
}

// =========================================================================
// 2. UI CONSTRUCTION (Retro Tactical Table, Ship Filters & Controls)
// =========================================================================
void ScoreBoardWidget::buildOverlayUi()
{
    // Reparent Designer's Back button into our structured layout so alignment stays exact
    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(110, 56, 110, 48);
    rootLayout->setSpacing(12);

    // --- Header Banner ---
    auto* lblTitle = new QLabel("TACTICAL SCOREBOARD", this);
    lblTitle->setAlignment(Qt::AlignCenter);
    lblTitle->setStyleSheet(
        "color: #7eeeff;"
        "font-family: 'Consolas', 'Courier New', monospace;"
        "font-size: 26px;"
        "font-weight: bold;"
        "letter-spacing: 3px;"
        "background: transparent;"
    );

    lblSummary = new QLabel("TERRAN COMMAND  //  SECTOR DEFENSE RECORDS", this);
    lblSummary->setAlignment(Qt::AlignCenter);
    lblSummary->setStyleSheet(
        "color: #9ab8d4;"
        "font-family: 'Consolas', 'Courier New', monospace;"
        "font-size: 12px;"
        "background: transparent;"
    );

    rootLayout->addWidget(lblTitle);
    rootLayout->addWidget(lblSummary);

    // --- Ship Filter Strip ---
    auto* filterRow = new QHBoxLayout();
    filterRow->setSpacing(10);
    filterRow->addStretch();

    auto makeFilterBtn = [this](const QString& label, const QString& filterValue) -> QPushButton*
    {
        auto* btn = new QPushButton(label, this);
        btn->setFixedSize(116, 32);
        btn->setCheckable(true);
        connect(btn, &QPushButton::clicked, this, [this, filterValue] {
            setShipFilter(filterValue);
        });
        return btn;
    };

    btnFilterAll    = makeFilterBtn("All Ships", "");
    btnFilterKatana = makeFilterBtn("Katana", "Katana");
    btnFilterSyn    = makeFilterBtn("Syn", "Syn");
    btnFilterAsgard = makeFilterBtn("Asgard", "Asgard");
    btnFilterAll->setChecked(true);

    filterRow->addWidget(btnFilterAll);
    filterRow->addWidget(btnFilterKatana);
    filterRow->addWidget(btnFilterSyn);
    filterRow->addWidget(btnFilterAsgard);
    filterRow->addStretch();
    rootLayout->addLayout(filterRow);

    // --- Framed High-Score Panel ---
    auto* tableFrame = new QFrame(this);
    tableFrame->setObjectName("scoreTableFrame");
    tableFrame->setStyleSheet(
        "#scoreTableFrame { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* frameLayout = new QVBoxLayout(tableFrame);
    frameLayout->setContentsMargins(18, 16, 18, 16);
    frameLayout->setSpacing(8);

    tableScores = new QTableWidget(0, 8, tableFrame);
    tableScores->setHorizontalHeaderLabels({
        "RANK", "PILOT", "SHIP", "STATUS", "SECTOR", "TURNS", "SCORE", "DATE"
    });
    tableScores->verticalHeader()->setVisible(false);
    tableScores->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableScores->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableScores->setSelectionMode(QAbstractItemView::SingleSelection);
    tableScores->setFocusPolicy(Qt::NoFocus);
    tableScores->setShowGrid(false);
    tableScores->setAlternatingRowColors(true);
    tableScores->setFrameShape(QFrame::NoFrame);

    tableScores->setStyleSheet(
        "QTableWidget {"
        "    background-color: rgba(8, 13, 26, 195);"
        "    alternate-background-color: rgba(16, 28, 50, 195);"
        "    color: #d8ecff;"
        "    font-family: 'Consolas', 'Courier New', monospace;"
        "    font-size: 13px;"
        "    border: 1px solid #2a5478;"
        "    selection-background-color: rgba(40, 184, 235, 70);"
        "    selection-color: #ffffff;"
        "}"
        "QHeaderView::section {"
        "    background-color: rgba(14, 26, 48, 240);"
        "    color: #7eeeff;"
        "    font-family: 'Consolas', 'Courier New', monospace;"
        "    font-size: 12px;"
        "    font-weight: bold;"
        "    padding: 8px 6px;"
        "    border: none;"
        "    border-bottom: 2px solid #2e6796;"
        "}"
        "QTableWidget::item {"
        "    padding: 6px 8px;"
        "}"
        "QScrollBar:vertical {"
        "    background: rgba(8, 13, 26, 220);"
        "    width: 10px;"
        "    border: none;"
        "}"
        "QScrollBar::handle:vertical {"
        "    background: #2f6994;"
        "    min-height: 24px;"
        "    border-radius: 3px;"
        "}"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {"
        "    height: 0px;"
        "}"
    );

    auto* header = tableScores->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::Fixed);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    header->setSectionResizeMode(2, QHeaderView::Fixed);
    header->setSectionResizeMode(3, QHeaderView::Fixed);
    header->setSectionResizeMode(4, QHeaderView::Fixed);
    header->setSectionResizeMode(5, QHeaderView::Fixed);
    header->setSectionResizeMode(6, QHeaderView::Fixed);
    header->setSectionResizeMode(7, QHeaderView::Fixed);

    tableScores->setColumnWidth(0, 68);
    tableScores->setColumnWidth(2, 110);
    tableScores->setColumnWidth(3, 110);
    tableScores->setColumnWidth(4, 88);
    tableScores->setColumnWidth(5, 84);
    tableScores->setColumnWidth(6, 110);
    tableScores->setColumnWidth(7, 155);

    lblEmptyState = new QLabel(
        "NO MISSION RECORDS YET\n\nEnter your pilot callsign on the Main Menu and launch a sortie to record your first score.",
        tableFrame
    );
    lblEmptyState->setAlignment(Qt::AlignCenter);
    lblEmptyState->setWordWrap(true);
    lblEmptyState->setStyleSheet(
        "color: #7b96b4;"
        "font-family: 'Consolas', 'Courier New', monospace;"
        "font-size: 14px;"
        "background: rgba(8, 13, 26, 170);"
        "border: 1px dashed #2a5478;"
        "padding: 36px;"
    );

    frameLayout->addWidget(tableScores, 1);
    frameLayout->addWidget(lblEmptyState, 1);
    rootLayout->addWidget(tableFrame, 1);

    // --- Bottom Action Row ---
    auto* bottomRow = new QHBoxLayout();
    btnClear = new QPushButton("Clear Records", this);
    btnClear->setFixedSize(160, 40);
    connect(btnClear, &QPushButton::clicked, this, &ScoreBoardWidget::clearScores);

    bottomRow->addWidget(btnClear);
    bottomRow->addStretch();
    bottomRow->addWidget(ui->pbtnBack);
    rootLayout->addLayout(bottomRow);
}

// =========================================================================
// 3. PUBLIC SCOREBOARD OPERATIONS (Add, Refresh, Clear & Filter)
// =========================================================================
QString ScoreBoardWidget::scoreFilePath()
{
    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir(dataDir).filePath("scores.json");
}

void ScoreBoardWidget::addScore(const ScoreEntry& entry)
{
    loadScoresFromDisk();

    ScoreEntry normalized = entry;
    normalized.pilotName = normalized.pilotName.trimmed();
    if (normalized.pilotName.isEmpty())
    {
        normalized.pilotName = "Commander";
    }
    if (normalized.shipName.trimmed().isEmpty())
    {
        normalized.shipName = "Unknown";
    }
    if (normalized.timestamp.isEmpty())
    {
        normalized.timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm");
    }

    highlightedTimestamp = normalized.timestamp;
    entries.push_back(normalized);
    std::sort(entries.begin(), entries.end(), compareScores);

    if (static_cast<int>(entries.size()) > kMaxStoredScores)
    {
        entries.resize(kMaxStoredScores);
    }

    saveScoresToDisk();
    setShipFilter("");
}

void ScoreBoardWidget::refreshScores()
{
    loadScoresFromDisk();
    populateTable();
}

void ScoreBoardWidget::clearScores()
{
    if (entries.empty())
    {
        return;
    }

    const auto reply = QMessageBox::question(
        this,
        "Clear High Scores",
        "Delete all recorded mission scores?\nThis action cannot be undone.",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    if (reply != QMessageBox::Yes)
    {
        return;
    }

    entries.clear();
    highlightedTimestamp.clear();
    saveScoresToDisk();
    populateTable();
}

void ScoreBoardWidget::setShipFilter(const QString& shipFilter)
{
    activeFilter = shipFilter;

    auto styleFilterBtn = [](QPushButton* btn, bool active)
    {
        btn->setChecked(active);
        btn->setStyleSheet(active
            ? "QPushButton { color: #ffdf55; border-image: url(:/ui/ui_btn_pressed.png) 0 0 0 0 stretch stretch; }"
            : ""
        );
    };

    styleFilterBtn(btnFilterAll,    activeFilter.isEmpty());
    styleFilterBtn(btnFilterKatana, activeFilter == "Katana");
    styleFilterBtn(btnFilterSyn,    activeFilter == "Syn");
    styleFilterBtn(btnFilterAsgard, activeFilter == "Asgard");

    populateTable();
}

// =========================================================================
// 4. JSON PERSISTENCE (Load & Save Local High Scores)
// =========================================================================
void ScoreBoardWidget::loadScoresFromDisk()
{
    entries.clear();

    QFile file(scoreFilePath());
    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return;
    }

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isArray())
    {
        return;
    }

    const QJsonArray arr = doc.array();
    for (const QJsonValue& val : arr)
    {
        if (!val.isObject())
        {
            continue;
        }

        const QJsonObject obj = val.toObject();
        ScoreEntry e;
        e.pilotName     = obj.value("pilot").toString("Commander");
        e.shipName      = obj.value("ship").toString("Unknown");
        e.victory       = obj.value("victory").toBool(false);
        e.sectorReached = obj.value("sector").toInt(1);
        e.turns         = obj.value("turns").toInt(0);
        e.score         = obj.value("score").toInt(0);
        e.timestamp     = obj.value("timestamp").toString();
        entries.push_back(e);
    }

    std::sort(entries.begin(), entries.end(), compareScores);
}

void ScoreBoardWidget::saveScoresToDisk() const
{
    const QString path = scoreFilePath();
    QDir().mkpath(QFileInfo(path).absolutePath());

    QJsonArray arr;
    for (const ScoreEntry& e : entries)
    {
        QJsonObject obj;
        obj["pilot"]     = e.pilotName;
        obj["ship"]      = e.shipName;
        obj["victory"]   = e.victory;
        obj["sector"]    = e.sectorReached;
        obj["turns"]     = e.turns;
        obj["score"]     = e.score;
        obj["timestamp"] = e.timestamp;
        arr.append(obj);
    }

    QFile file(path);
    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        file.write(QJsonDocument(arr).toJson(QJsonDocument::Indented));
    }
}

// =========================================================================
// 5. TABLE POPULATION (Filtered, Rank-Colored Rows)
// =========================================================================
void ScoreBoardWidget::populateTable()
{
    std::vector<ScoreEntry> visible;
    visible.reserve(entries.size());
    for (const ScoreEntry& e : entries)
    {
        if (activeFilter.isEmpty() || e.shipName.compare(activeFilter, Qt::CaseInsensitive) == 0)
        {
            visible.push_back(e);
        }
    }

    const int victories = static_cast<int>(std::count_if(
        entries.begin(), entries.end(), [](const ScoreEntry& e) { return e.victory; }
    ));

    if (entries.empty())
    {
        lblSummary->setText("TERRAN COMMAND  //  NO SORTIES LOGGED YET");
    }
    else
    {
        lblSummary->setText(
            QString("TERRAN COMMAND  //  %1 SORTIES LOGGED  |  %2 VICTORIES  |  TOP SCORE: %3")
                .arg(entries.size())
                .arg(victories)
                .arg(entries.front().score)
        );
    }

    btnClear->setEnabled(!entries.empty());

    const bool hasRows = !visible.empty();
    tableScores->setVisible(hasRows);
    lblEmptyState->setVisible(!hasRows);
    if (!hasRows)
    {
        lblEmptyState->setText(
            entries.empty()
                ? "NO MISSION RECORDS YET\n\nEnter your pilot callsign on the Main Menu and launch a sortie to record your first score."
                : QString("NO RECORDS FOR %1 YET\n\nLaunch a run with the %1 to claim the top rank.")
                      .arg(activeFilter.toUpper())
        );
        tableScores->setRowCount(0);
        return;
    }

    tableScores->setRowCount(static_cast<int>(visible.size()));

    for (int row = 0; row < static_cast<int>(visible.size()); ++row)
    {
        const ScoreEntry& e = visible[row];
        tableScores->setRowHeight(row, 34);

        const QColor rankColor = row == 0 ? QColor("#ffdf55")
                               : row == 1 ? QColor("#e2f1ff")
                               : row == 2 ? QColor("#e8a268")
                                          : QColor("#8ea8c4");

        auto makeCell = [](const QString& text, Qt::Alignment align, const QColor& color, bool bold = false)
        {
            auto* item = new QTableWidgetItem(text);
            item->setTextAlignment(align);
            item->setForeground(color);
            if (bold)
            {
                QFont f = item->font();
                f.setBold(true);
                item->setFont(f);
            }
            return item;
        };

        tableScores->setItem(row, 0, makeCell(QString("#%1").arg(row + 1), Qt::AlignCenter, rankColor, row < 3));
        tableScores->setItem(row, 1, makeCell(e.pilotName, Qt::AlignVCenter | Qt::AlignLeft, QColor("#ffffff"), row == 0));
        tableScores->setItem(row, 2, makeCell(e.shipName, Qt::AlignCenter, QColor("#7eeeff")));
        tableScores->setItem(row, 3, makeCell(
            e.victory ? "VICTORY" : "DEFEAT",
            Qt::AlignCenter,
            e.victory ? QColor("#52e078") : QColor("#ff6e7a"),
            true
        ));
        tableScores->setItem(row, 4, makeCell(QString("Sector %1").arg(e.sectorReached), Qt::AlignCenter, QColor("#d8ecff")));
        tableScores->setItem(row, 5, makeCell(QString::number(e.turns), Qt::AlignCenter, QColor("#b8d0e8")));
        tableScores->setItem(row, 6, makeCell(QString::number(e.score), Qt::AlignCenter, QColor("#ffdf55"), true));
        tableScores->setItem(row, 7, makeCell(e.timestamp, Qt::AlignCenter, QColor("#8ea8c4")));

        if (!highlightedTimestamp.isEmpty() && e.timestamp == highlightedTimestamp)
        {
            tableScores->selectRow(row);
        }
    }
}
