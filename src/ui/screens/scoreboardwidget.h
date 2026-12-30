//
// Created by hendrikkr on 26.12.2026.
//

#ifndef GATEBOUND_SCOREBOARDWIDGET_H
#define GATEBOUND_SCOREBOARDWIDGET_H

#include <QString>
#include <QWidget>
#include <vector>

class QLabel;
class QPushButton;
class QTableWidget;

QT_BEGIN_NAMESPACE

namespace Ui {
    class ScoreBoardWidget;
}

QT_END_NAMESPACE

// =========================================================================
// 1. SCORE ENTRY DATA STRUCT (Serialized to JSON in AppDataLocation)
// =========================================================================
struct ScoreEntry
{
    QString pilotName;
    QString shipName;
    bool victory = false;
    int sectorReached = 1;
    int turns = 0;
    int score = 0;
    QString timestamp;
};

// =========================================================================
// 2. SCOREBOARD WIDGET (Screen 3: Persistent High Scores & Ship Filters)
// =========================================================================
class ScoreBoardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ScoreBoardWidget(QWidget* parent = nullptr);
    ~ScoreBoardWidget() override;

    // Appends a finished run, persists to disk, refreshes UI, and highlights the new entry
    void addScore(const ScoreEntry& entry);

    // Reloads scores from disk and repopulates the scoreboard table
    void refreshScores();

    // Clears all persisted high-score entries after user confirmation
    void clearScores();

    // Returns the resolved local JSON storage path for scores
    static QString scoreFilePath();

signals:
    void backClicked();

private:
    void buildOverlayUi();
    void loadScoresFromDisk();
    void saveScoresToDisk() const;
    void populateTable();
    void setShipFilter(const QString& shipFilter);

    Ui::ScoreBoardWidget* ui = nullptr;

    std::vector<ScoreEntry> entries;
    QString activeFilter;         // Empty = show all ships
    QString highlightedTimestamp; // Highlights most recently added run

    QLabel* lblSummary = nullptr;
    QLabel* lblEmptyState = nullptr;
    QTableWidget* tableScores = nullptr;
    QPushButton* btnFilterAll = nullptr;
    QPushButton* btnFilterKatana = nullptr;
    QPushButton* btnFilterSyn = nullptr;
    QPushButton* btnFilterAsgard = nullptr;
    QPushButton* btnClear = nullptr;
};


#endif //GATEBOUND_SCOREBOARDWIDGET_H
