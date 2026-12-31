//
// Created by Sharo on 28.12.2026.
//

#ifndef GATEBOUND_CARDWIDGET_H
#define GATEBOUND_CARDWIDGET_H

#include <QColor>
#include <QPixmap>
#include <QWidget>

#include "core/cards/Card.h"

class QEnterEvent;
class QMouseEvent;
class QPaintEvent;
class QPropertyAnimation;

// =========================================================================
// CARD WIDGET (Reusable 8-Bit Combat Card Component for Hand, Deck & Rewards)
// =========================================================================
class CardWidget : public QWidget
{
    Q_OBJECT
    // Animated vertical hover lift (0.0 = resting, kHoverHeadroom = fully raised)
    Q_PROPERTY(qreal hoverOffset READ getHoverOffset WRITE setHoverOffset)

public:
    // =========================================================================
    // 1. DEFAULT GEOMETRY CONSTANTS (Exact 3x Scale of 48x68 Pixel-Art Card)
    // =========================================================================
    static constexpr int kDefaultCardWidth = 144;
    static constexpr int kDefaultCardHeight = 204;
    static constexpr int kHoverHeadroom = 8;

    // =========================================================================
    // 2. CONSTRUCTORS & DESTRUCTOR
    // =========================================================================
    explicit CardWidget(QWidget* parent = nullptr);
    explicit CardWidget(const Card& card, int handIndex = -1, QWidget* parent = nullptr);
    ~CardWidget() override = default;

    // =========================================================================
    // 3. PUBLIC CARD DATA & STATE INTERFACE
    // =========================================================================
    void setCard(const Card& card);
    const Card& getCard() const { return cardData; }

    void setHandIndex(int index) { handIndex = index; }
    int getHandIndex() const { return handIndex; }

    // Playable cards highlight and lift on hover; unaffordable cards dim with red energy cost
    void setPlayable(bool isPlayable);
    bool isPlayable() const { return playable; }

    // Optional persistent highlight (e.g. for card selection, rewards, or deck inspection)
    void setSelected(bool isSelected);
    bool isSelected() const { return selected; }

    // Optional live damage preview modifiers (e.g. Lock-On, Shield bonus, Syn Gatling bonus hits)
    void setDamageModifiers(int bonusPerHit, int flatBonus = 0, int bonusHits = 0);

    // Scales the widget cleanly while preserving the 192:272 frame aspect + hover headroom
    void setCardWidth(int cardWidth);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    // =========================================================================
    // 4. USER INTERACTION SIGNALS
    // =========================================================================
    void clicked(int handIndex);
    void cardClicked(const Card& card);
    void hovered(int handIndex, bool isHovered);

protected:
    // =========================================================================
    // 5. QT PAINTING & MOUSE EVENT OVERRIDES
    // =========================================================================
    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    // =========================================================================
    // 6. INTERNAL HELPERS (Assets, Styling, Tooltip & Hover Animation)
    // =========================================================================
    qreal getHoverOffset() const { return hoverOffset; }
    void setHoverOffset(qreal offset);
    void animateHover(qreal targetOffset);

    void reloadAssets();
    void updateTooltip();
    QColor typeAccentColor() const;
    QString formatTypeBanner() const;

    static QString resolveFrameResource(const std::string& cardType);
    static QString resolveSpriteResource(const std::string& spriteFilename);
    static QPixmap trimTransparentMargins(const QPixmap& source);

    // =========================================================================
    // 7. CARD DATA, INTERACTION STATE & CACHED PIXMAPS
    // =========================================================================
    Card cardData;
    int handIndex = -1;
    bool playable = true;
    bool selected = false;
    bool mouseHovered = false;
    bool mousePressed = false;
    bool spriteIsUiIcon = false;

    int damageBonusPerHit = 0;
    int damageFlatBonus = 0;
    int damageBonusHits = 0;

    qreal hoverOffset = 0.0;
    QPropertyAnimation* hoverAnim = nullptr;

    // Cached source art (loaded once per setCard() call, never reloaded inside paintEvent)
    QPixmap framePixmap;
    QPixmap spritePixmap;
    QPixmap cachedScaledFrame;
    QSize cachedFrameSize;
};

#endif //GATEBOUND_CARDWIDGET_H
