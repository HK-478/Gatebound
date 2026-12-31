//
// Created by Sharo on 28.12.2026.
//

#include "cardwidget.h"

#include <QEasingCurve>
#include <QEnterEvent>
#include <QFile>
#include <QFont>
#include <QFontMetrics>
#include <QImage>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPropertyAnimation>
#include <QStringList>

#include <algorithm>
#include <cmath>
#include <vector>

#include "core/cards/Card.h"

// =========================================================================
// 0. FILE-LOCAL RENDERING HELPERS (Only Visible Inside cardwidget.cpp)
// =========================================================================
namespace
{
struct StatPill
{
    QString text;
    QString compactText;
    QColor color;
};

// Extracts concise combat-value pills so players can scan card stats at a glance
std::vector<StatPill> collectStatPills(const Card& card, int bonusPerHit, int flatBonus, int bonusHits)
{
    std::vector<StatPill> pills;

    if (card.damage > 0)
    {
        const int hits = std::max(1, card.hits) + std::max(0, bonusHits);
        const int effectivePerHit = std::max(0, card.damage + bonusPerHit);
        const bool boosted = (bonusPerHit > 0 || flatBonus > 0 || bonusHits > 0);
        const QColor dmgColor = boosted ? QColor("#ffdf55") : QColor("#ff6e7a");

        QString dmg;
        QString compact;
        if (hits > 1)
        {
            dmg = flatBonus > 0
                ? QString("%1x%2+%3").arg(effectivePerHit).arg(hits).arg(flatBonus)
                : QString("%1x%2 DMG").arg(effectivePerHit).arg(hits);
            compact = QString("%1x%2").arg(effectivePerHit).arg(hits);
        }
        else
        {
            const int total = effectivePerHit + flatBonus;
            dmg = QString("%1 DMG").arg(total);
            compact = QString("%1D").arg(total);
        }
        pills.push_back({dmg, compact, dmgColor});
    }
    if (card.shield > 0)
    {
        pills.push_back({
            QString("+%1 SHD").arg(card.shield),
            QString("+%1S").arg(card.shield),
            QColor("#48dcff")
        });
    }
    if (card.evasion > 0)
    {
        pills.push_back({
            QString("+%1 EVA").arg(card.evasion),
            QString("+%1EV").arg(card.evasion),
            QColor("#6ef5c8")
        });
    }
    if (card.hullRepair > 0)
    {
        pills.push_back({
            QString("+%1 HULL").arg(card.hullRepair),
            QString("+%1HP").arg(card.hullRepair),
            QColor("#52e078")
        });
    }
    if (card.energyGain > 0)
    {
        pills.push_back({
            QString("+%1 NRG").arg(card.energyGain),
            QString("+%1E").arg(card.energyGain),
            QColor("#ffdf55")
        });
    }
    if (card.drawCards > 0)
    {
        pills.push_back({
            QString("+%1 DRW").arg(card.drawCards),
            QString("+%1C").arg(card.drawCards),
            QColor("#d8ecff")
        });
    }

    // Add concise badge for key special mechanics when the pill strip still has space
    if (pills.size() < 3 && !card.specialEffect.empty() && card.specialEffect != "NONE")
    {
        if (card.specialEffect == "PIERCE_SHIELD")
        {
            pills.push_back({QString("PRC %1%").arg(card.specialValue), "PRC", QColor("#ffb85c")});
        }
        else if (card.specialEffect == "LOCK_ON")
        {
            pills.push_back({QString("LCK +%1").arg(card.specialValue), QString("L+%1").arg(card.specialValue), QColor("#ff9b55")});
        }
        else if (card.specialEffect == "INTERCEPT_MISSILE")
        {
            pills.push_back({"CIWS", "CIWS", QColor("#7eeeff")});
        }
        else if (card.specialEffect == "GATLING_STACK")
        {
            pills.push_back({QString("STK +%1").arg(card.specialValue), QString("S+%1").arg(card.specialValue), QColor("#ffd452")});
        }
        else if (card.specialEffect == "SHIELD_BOOST")
        {
            pills.push_back({QString("BST +%1").arg(card.specialValue), QString("B+%1").arg(card.specialValue), QColor("#48dcff")});
        }
        else if (card.specialEffect == "OVERLOAD_BEAM")
        {
            pills.push_back({"OVRLD", "OVL", QColor("#ffd452")});
        }
        else if (card.specialEffect == "SHIELD_DAMAGE_BONUS")
        {
            pills.push_back({QString("+%1%SHD").arg(card.specialValue), "+SHD", QColor("#7eeeff")});
        }
    }

    if (card.exhaust && pills.size() < 3)
    {
        pills.push_back({"EXHAUST", "EXH", QColor("#ff9b55")});
    }

    return pills;
}

// Shrinks a font's pixel size until wrapped text fits cleanly inside the target box
QFont fitWrappedFont(QFont baseFont,
                     const QRectF& bounds,
                     const QString& text,
                     int flags,
                     int maxPixelSize,
                     int minPixelSize)
{
    const QRect targetRect(0, 0, std::max(1, static_cast<int>(std::floor(bounds.width()))), 1000);
    const int maxHeight = std::max(1, static_cast<int>(std::floor(bounds.height())));

    for (int px = maxPixelSize; px >= minPixelSize; --px)
    {
        baseFont.setPixelSize(px);
        const QFontMetrics fm(baseFont);
        const QRect needed = fm.boundingRect(targetRect, flags, text);
        if (needed.height() <= maxHeight && needed.width() <= targetRect.width())
        {
            return baseFont;
        }
    }

    baseFont.setPixelSize(minPixelSize);
    return baseFont;
}

// Converts internal CSV special_effect tokens (e.g. "PIERCE_SHIELD") into readable tooltip labels
QString formatSpecialEffect(const std::string& effect, int value)
{
    if (effect.empty() || effect == "NONE")
    {
        return {};
    }

    QString readable = QString::fromStdString(effect).replace('_', ' ');
    readable = readable.toLower();
    if (!readable.isEmpty())
    {
        readable[0] = readable[0].toUpper();
        for (int i = 1; i < readable.size(); ++i)
        {
            if (readable[i - 1] == ' ')
            {
                readable[i] = readable[i].toUpper();
            }
        }
    }

    if (value > 0)
    {
        return QString("%1 (%2)").arg(readable).arg(value);
    }
    return readable;
}
} // namespace

// =========================================================================
// 1. CONSTRUCTORS (Initialize Animation, Size Policy & Initial Card Data)
// =========================================================================
CardWidget::CardWidget(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TranslucentBackground, true);
    setMouseTracking(true);
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    // Smooth vertical hover lift animation driven by the Qt property system
    hoverAnim = new QPropertyAnimation(this, "hoverOffset", this);
    hoverAnim->setDuration(110);
    hoverAnim->setEasingCurve(QEasingCurve::OutCubic);

    setFixedSize(kDefaultCardWidth, kDefaultCardHeight + kHoverHeadroom);
    reloadAssets();
    updateTooltip();
}

CardWidget::CardWidget(const Card& card, int index, QWidget* parent)
    : CardWidget(parent)
{
    handIndex = index;
    setCard(card);
}

// =========================================================================
// 2. PUBLIC INTERFACE (Data Binding, Playability, Selection & Scaling)
// =========================================================================
void CardWidget::setCard(const Card& card)
{
    cardData = card;
    reloadAssets();
    updateTooltip();
    update();
}

void CardWidget::setPlayable(bool isPlayable)
{
    if (playable == isPlayable)
    {
        return;
    }

    playable = isPlayable;
    setCursor(playable ? Qt::PointingHandCursor : Qt::ArrowCursor);

    if (!playable)
    {
        mousePressed = false;
        animateHover(selected ? kHoverHeadroom * 0.6 : 0.0);
    }
    else if (mouseHovered)
    {
        animateHover(static_cast<qreal>(kHoverHeadroom));
    }

    updateTooltip();
    update();
}

void CardWidget::setSelected(bool isSelected)
{
    if (selected == isSelected)
    {
        return;
    }

    selected = isSelected;
    if (selected)
    {
        animateHover(static_cast<qreal>(kHoverHeadroom));
    }
    else if (!mouseHovered || !playable)
    {
        animateHover(0.0);
    }
    update();
}

void CardWidget::setDamageModifiers(int bonusPerHit, int flatBonus, int bonusHits)
{
    if (damageBonusPerHit == bonusPerHit && damageFlatBonus == flatBonus && damageBonusHits == bonusHits)
    {
        return;
    }

    damageBonusPerHit = bonusPerHit;
    damageFlatBonus = flatBonus;
    damageBonusHits = bonusHits;
    updateTooltip();
    update();
}

void CardWidget::setCardWidth(int cardWidth)
{
    const int clampedWidth = std::clamp(cardWidth, 104, 192);
    // Preserve exact 192:272 aspect ratio of the pixel-art card frame
    const int cardHeight = static_cast<int>(std::lround(clampedWidth * (272.0 / 192.0)));
    setFixedSize(clampedWidth, cardHeight + kHoverHeadroom);
    cachedFrameSize = QSize();
    update();
}

QSize CardWidget::sizeHint() const
{
    return QSize(kDefaultCardWidth, kDefaultCardHeight + kHoverHeadroom);
}

QSize CardWidget::minimumSizeHint() const
{
    return QSize(108, 153 + kHoverHeadroom);
}

// =========================================================================
// 3. MOUSE & HOVER INTERACTION EVENTS
// =========================================================================
void CardWidget::enterEvent(QEnterEvent* event)
{
    QWidget::enterEvent(event);
    mouseHovered = true;

    if (playable)
    {
        animateHover(static_cast<qreal>(kHoverHeadroom));
    }

    emit hovered(handIndex, true);
    update();
}

void CardWidget::leaveEvent(QEvent* event)
{
    QWidget::leaveEvent(event);
    mouseHovered = false;
    mousePressed = false;

    if (!selected)
    {
        animateHover(0.0);
    }

    emit hovered(handIndex, false);
    update();
}

void CardWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && playable)
    {
        mousePressed = true;
        update();
        event->accept();
        return;
    }

    QWidget::mousePressEvent(event);
}

void CardWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && mousePressed)
    {
        mousePressed = false;
        update();

        // Standard button semantics: only fire click if cursor is still over the card on release
        if (playable && rect().contains(event->position().toPoint()))
        {
            emit clicked(handIndex);
            emit cardClicked(cardData);
        }

        event->accept();
        return;
    }

    QWidget::mouseReleaseEvent(event);
}

// =========================================================================
// 4. CUSTOM 8-BIT CARD RENDERING (Aligned Pixel-Accurately to 192x272 Frame)
// =========================================================================
void CardWidget::paintEvent(QPaintEvent* /*event*/)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::TextAntialiasing, true);
    // Keep SmoothPixmapTransform OFF so 8-bit pixel-art frames and sprites stay razor-sharp
    painter.setRenderHint(QPainter::SmoothPixmapTransform, false);

    // Reserve top headroom for the upward hover lift; depress by 2px while clicked
    const int cardW = width();
    const int cardH = std::max(1, height() - kHoverHeadroom);
    const qreal pressDrop = mousePressed ? 2.0 : 0.0;
    const qreal topY = std::clamp(
        static_cast<qreal>(kHoverHeadroom) - hoverOffset + pressDrop,
        0.0,
        static_cast<qreal>(kHoverHeadroom)
    );
    const QRectF cardRect(0.0, topY, static_cast<qreal>(cardW), static_cast<qreal>(cardH));

    // Helper mapping coordinates from the native 192x272 pixel-art template onto cardRect
    const qreal scaleX = cardRect.width() / 192.0;
    const qreal scaleY = cardRect.height() / 272.0;
    const auto mapRect = [&](qreal sx, qreal sy, qreal sw, qreal sh) -> QRectF
    {
        return QRectF(
            cardRect.left() + sx * scaleX,
            cardRect.top() + sy * scaleY,
            sw * scaleX,
            sh * scaleY
        );
    };

    const QColor accent = typeAccentColor();
    const qreal liftRatio = std::clamp(hoverOffset / static_cast<qreal>(kHoverHeadroom), 0.0, 1.0);

    // --- A. Subtle Elevation Shadow Underneath Lifted Card ---
    if (liftRatio > 0.05)
    {
        const QRectF shadowRect(
            cardRect.left() + 6.0 * scaleX,
            cardRect.bottom() - 4.0,
            cardRect.width() - 12.0 * scaleX,
            std::min(static_cast<qreal>(height()) - cardRect.bottom() + 2.0, 8.0)
        );
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0, 0, 0, static_cast<int>(125 * liftRatio)));
        painter.drawRoundedRect(shadowRect, 4.0, 4.0);
    }

    // --- B. Crisp 8-Bit Card Frame Background (Nearest-Neighbor Scaled & Cached) ---
    if (!framePixmap.isNull())
    {
        const QSize targetFrameSize(cardW, cardH);
        if (cachedFrameSize != targetFrameSize || cachedScaledFrame.isNull())
        {
            cachedScaledFrame = framePixmap.scaled(
                targetFrameSize,
                Qt::IgnoreAspectRatio,
                Qt::FastTransformation
            );
            cachedFrameSize = targetFrameSize;
        }
        painter.drawPixmap(QPoint(0, static_cast<int>(std::lround(topY))), cachedScaledFrame);
    }

    // --- C. Top-Left Energy Cost Badge (Native Box: x=16..44, y=16..44) ---
    const QRectF energyRect = mapRect(16.0, 16.0, 28.0, 28.0);
    QFont energyFont("Consolas");
    energyFont.setBold(true);
    energyFont.setPixelSize(std::max(10, static_cast<int>(std::lround(17.0 * scaleY))));
    painter.setFont(energyFont);

    const QString energyText = QString::number(cardData.energyCost);
    painter.setPen(QColor(5, 8, 16, 220));
    painter.drawText(energyRect.translated(1.0, 1.0), Qt::AlignCenter, energyText);
    painter.setPen(playable ? QColor("#ffdf55") : QColor("#ff5a6a"));
    painter.drawText(energyRect, Qt::AlignCenter, energyText);

    // --- D. Top-Right Card Title Bar (Native Box: x=50..176, y=14..48) ---
    const QRectF titleRect = mapRect(52.0, 14.0, 122.0, 34.0);
    const QString cardName = QString::fromStdString(cardData.name);
    QFont titleBase("Segoe UI");
    titleBase.setBold(true);
    const QFont titleFont = fitWrappedFont(
        titleBase,
        titleRect,
        cardName,
        Qt::AlignCenter | Qt::TextWordWrap,
        std::max(9, static_cast<int>(std::lround(13.0 * scaleY))),
        7
    );
    painter.setFont(titleFont);
    painter.setPen(QColor(4, 7, 14, 210));
    painter.drawText(titleRect.translated(1.0, 1.0), Qt::AlignCenter | Qt::TextWordWrap, cardName);
    painter.setPen((mouseHovered && playable) || selected ? QColor("#ffffff") : QColor("#e8f4ff"));
    painter.drawText(titleRect, Qt::AlignCenter | Qt::TextWordWrap, cardName);

    // --- E. Middle Artwork Viewport (Native Box: x=18..174, y=56..156) ---
    const QRectF artBox = mapRect(18.0, 56.0, 156.0, 100.0);
    const std::vector<StatPill> pills = collectStatPills(cardData, damageBonusPerHit, damageFlatBonus, damageBonusHits);
    const qreal pillStripHeight = pills.empty() ? 0.0 : (22.0 * scaleY);

    // Draw centered 8-bit weapon or icon sprite in the upper/center viewport
    if (!spritePixmap.isNull())
    {
        const QRectF spriteArea(
            artBox.left() + 8.0 * scaleX,
            artBox.top() + 5.0 * scaleY,
            artBox.width() - 16.0 * scaleX,
            artBox.height() - pillStripHeight - 8.0 * scaleY
        );

        // Keep square UI icons comfortably framed while wide weapons span the viewport
        const qreal maxSpriteW = spriteIsUiIcon ? spriteArea.width() * 0.56 : spriteArea.width() * 0.94;
        const qreal maxSpriteH = spriteIsUiIcon ? spriteArea.height() * 0.86 : spriteArea.height() * 0.92;

        const QPixmap scaledSprite = spritePixmap.scaled(
            std::max(1, static_cast<int>(std::floor(maxSpriteW))),
            std::max(1, static_cast<int>(std::floor(maxSpriteH))),
            Qt::KeepAspectRatio,
            Qt::FastTransformation
        );

        const int drawX = static_cast<int>(std::lround(spriteArea.center().x() - scaledSprite.width() / 2.0));
        const int drawY = static_cast<int>(std::lround(spriteArea.center().y() - scaledSprite.height() / 2.0));
        painter.drawPixmap(drawX, drawY, scaledSprite);
    }

    // Draw compact stat pills neatly across the bottom of the artwork viewport
    if (!pills.empty())
    {
        QFont pillFont("Consolas");
        pillFont.setBold(true);
        pillFont.setPixelSize(std::max(7, static_cast<int>(std::lround(10.5 * scaleY))));
        painter.setFont(pillFont);
        const QFontMetrics fm(pillFont);

        const qreal padX = 4.0 * scaleX;
        const qreal gap = 4.0 * scaleX;
        const qreal maxRowW = artBox.width() - 8.0 * scaleX;

        // Automatically switch to ultra-compact labels if a multi-effect card has 3+ pills
        bool useCompact = false;
        qreal totalW = 0.0;
        for (const StatPill& pill : pills)
        {
            totalW += fm.horizontalAdvance(pill.text) + padX * 2.0;
        }
        totalW += gap * static_cast<qreal>(pills.size() - 1);

        if (totalW > maxRowW)
        {
            useCompact = true;
            totalW = 0.0;
            for (const StatPill& pill : pills)
            {
                totalW += fm.horizontalAdvance(pill.compactText) + padX * 2.0;
            }
            totalW += gap * static_cast<qreal>(pills.size() - 1);
        }

        const qreal pillH = std::max(11.0, 17.0 * scaleY);
        const qreal pillY = artBox.bottom() - pillH - 3.0 * scaleY;
        qreal cursorX = artBox.center().x() - totalW / 2.0;

        for (const StatPill& pill : pills)
        {
            const QString& label = useCompact ? pill.compactText : pill.text;
            const qreal pillW = fm.horizontalAdvance(label) + padX * 2.0;
            const QRectF pillRect(cursorX, pillY, pillW, pillH);

            painter.setPen(QPen(QColor(pill.color.red(), pill.color.green(), pill.color.blue(), 170), 1.0));
            painter.setBrush(QColor(8, 13, 24, 215));
            painter.drawRoundedRect(pillRect, 2.5, 2.5);

            painter.setPen(pill.color);
            painter.drawText(pillRect, Qt::AlignCenter, label);

            cursorX += pillW + gap;
        }
    }

    // --- F. Dotted Type / Weapon-Class Strip (Native Box Between Dots: x=38..154, y=160..176) ---
    const QRectF typeRect = mapRect(38.0, 160.0, 116.0, 16.0);
    QFont typeFont("Consolas");
    typeFont.setBold(true);
    typeFont.setPixelSize(std::max(7, static_cast<int>(std::lround(10.0 * scaleY))));
    const QString banner = formatTypeBanner();
    while (typeFont.pixelSize() > 6 && QFontMetrics(typeFont).horizontalAdvance(banner) > typeRect.width())
    {
        typeFont.setPixelSize(typeFont.pixelSize() - 1);
    }
    painter.setFont(typeFont);
    painter.setPen(accent);
    painter.drawText(typeRect, Qt::AlignCenter, banner);

    // --- G. Bottom Description Box (Native Box: x=18..174, y=178..250) ---
    const QRectF descRect = mapRect(22.0, 180.0, 148.0, 68.0);
    const QString descText = QString::fromStdString(cardData.description);
    QFont descBase("Segoe UI");
    const QFont descFont = fitWrappedFont(
        descBase,
        descRect,
        descText,
        Qt::AlignCenter | Qt::TextWordWrap,
        std::max(8, static_cast<int>(std::lround(11.5 * scaleY))),
        7
    );
    painter.setFont(descFont);
    painter.setPen(QColor("#d4e6f8"));
    painter.drawText(descRect, Qt::AlignCenter | Qt::TextWordWrap, descText);

    // --- H. Unplayable Dimming Mask (When Player Lacks Energy for This Card) ---
    if (!playable)
    {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(6, 10, 20, 130));
        painter.drawRoundedRect(cardRect.adjusted(2.0, 2.0, -2.0, -2.0), 6.0, 6.0);

        // Repaint energy cost crisply on top of the dim overlay so the red cost stands out clearly
        painter.setFont(energyFont);
        painter.setPen(QColor(5, 8, 16, 230));
        painter.drawText(energyRect.translated(1.0, 1.0), Qt::AlignCenter, energyText);
        painter.setPen(QColor("#ff5a6a"));
        painter.drawText(energyRect, Qt::AlignCenter, energyText);
    }

    // --- I. Hover / Selection Highlight Outline ---
    if ((playable && liftRatio > 0.05) || selected)
    {
        const qreal intensity = selected ? 1.0 : liftRatio;
        QColor glowColor = selected ? QColor("#ffffff") : accent;
        glowColor.setAlpha(static_cast<int>(220 * intensity));

        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(glowColor, 2.0));
        painter.drawRoundedRect(cardRect.adjusted(1.0, 1.0, -1.0, -1.0), 5.0, 5.0);
    }
}

// =========================================================================
// 5. INTERNAL HELPERS (Hover Animation, Resource Resolution & Tooltips)
// =========================================================================
void CardWidget::setHoverOffset(qreal offset)
{
    if (qFuzzyCompare(hoverOffset, offset))
    {
        return;
    }

    hoverOffset = offset;
    update();
}

void CardWidget::animateHover(qreal targetOffset)
{
    if (!hoverAnim)
    {
        setHoverOffset(targetOffset);
        return;
    }

    hoverAnim->stop();
    hoverAnim->setStartValue(hoverOffset);
    hoverAnim->setEndValue(targetOffset);
    hoverAnim->start();
}

void CardWidget::reloadAssets()
{
    framePixmap = QPixmap(resolveFrameResource(cardData.type));
    cachedScaledFrame = QPixmap();
    cachedFrameSize = QSize();

    const QString spriteRes = resolveSpriteResource(cardData.sprite);
    spriteIsUiIcon = spriteRes.startsWith(":/ui/");
    spritePixmap = spriteRes.isEmpty() ? QPixmap() : trimTransparentMargins(QPixmap(spriteRes));
}

void CardWidget::updateTooltip()
{
    if (cardData.name.empty())
    {
        setToolTip({});
        return;
    }

    const QColor accent = typeAccentColor();
    QStringList statLines;
    if (cardData.damage > 0)
    {
        const int hits = std::max(1, cardData.hits) + std::max(0, damageBonusHits);
        const int perHit = std::max(0, cardData.damage + damageBonusPerHit);
        const int total = perHit * hits + damageFlatBonus;
        statLines << (hits > 1
            ? QString("Damage: %1 x %2 (%3 total)").arg(perHit).arg(hits).arg(total)
            : QString("Damage: %1").arg(total));
    }
    if (cardData.shield > 0)      statLines << QString("Shield: +%1").arg(cardData.shield);
    if (cardData.evasion > 0)     statLines << QString("Evasion: +%1%").arg(cardData.evasion);
    if (cardData.hullRepair > 0) statLines << QString("Hull Repair: +%1").arg(cardData.hullRepair);
    if (cardData.energyGain > 0) statLines << QString("Energy Gain: +%1").arg(cardData.energyGain);
    if (cardData.drawCards > 0)  statLines << QString("Draw Cards: +%1").arg(cardData.drawCards);

    const QString specialLabel = formatSpecialEffect(cardData.specialEffect, cardData.specialValue);
    if (!specialLabel.isEmpty())
    {
        statLines << QString("Special: %1").arg(specialLabel);
    }

    QString html = QString(
        "<div style='min-width: 190px;'>"
        "<b style='color:%1;'>%2</b> "
        "<span style='color:#ffdf55;'>[%3 Energy]</span><br/>"
        "<span style='color:#9ab8d4;'>%4</span>"
    )
        .arg(accent.name())
        .arg(QString::fromStdString(cardData.name).toHtmlEscaped())
        .arg(cardData.energyCost)
        .arg(formatTypeBanner().toHtmlEscaped());

    if (!statLines.isEmpty())
    {
        html += "<br/><span style='color:#d8ecff;'>" + statLines.join(" | ") + "</span>";
    }

    if (!cardData.description.empty())
    {
        html += "<br/><br/>" + QString::fromStdString(cardData.description).toHtmlEscaped();
    }

    if (cardData.exhaust)
    {
        html += "<br/><span style='color:#ff9b55;'><b>Exhaust:</b> Removed for the rest of this combat once played.</span>";
    }

    if (!playable)
    {
        html += "<br/><br/><b style='color:#ff5a6a;'>Not enough Energy</b>";
    }

    html += "</div>";
    setToolTip(html);
}

QColor CardWidget::typeAccentColor() const
{
    if (cardData.type == "Attack")  return QColor("#ff6e7a");
    if (cardData.type == "Defense") return QColor("#46dcff");
    if (cardData.type == "Special") return QColor("#ffd452");
    return QColor("#54e696"); // Utility & fallback
}

QString CardWidget::formatTypeBanner() const
{
    QString typeShort = QString::fromStdString(cardData.type).toUpper();
    QString weaponTag = QString::fromStdString(cardData.weaponClass);

    if (weaponTag.isEmpty() || weaponTag == "None")
    {
        return typeShort.isEmpty() ? QString("CARD") : typeShort;
    }

    if (typeShort == "ATTACK")       typeShort = "ATK";
    else if (typeShort == "DEFENSE") typeShort = "DEF";
    else if (typeShort == "UTILITY") typeShort = "UTIL";
    else if (typeShort == "SPECIAL") typeShort = "SPEC";

    if (weaponTag == "PointDefense") weaponTag = "CIWS";

    return QString("%1 %2 %3").arg(typeShort, QChar(0x2022), weaponTag.toUpper());
}

QString CardWidget::resolveFrameResource(const std::string& cardType)
{
    if (cardType == "Attack")  return ":/ui/ui_card_attack.png";
    if (cardType == "Defense") return ":/ui/ui_card_defense.png";
    if (cardType == "Special") return ":/ui/ui_card_special.png";
    return ":/ui/ui_card_utility.png";
}

QString CardWidget::resolveSpriteResource(const std::string& spriteFilename)
{
    if (spriteFilename.empty())
    {
        return {};
    }

    const QString file = QString::fromStdString(spriteFilename);
    if (file.startsWith(":/"))
    {
        return file;
    }

    // Weapon/missile/projectile sprites live in :/weapons, while stat icons live in :/ui
    const QString weaponsPath = ":/weapons/" + file;
    if (QFile::exists(weaponsPath))
    {
        return weaponsPath;
    }

    const QString uiPath = ":/ui/" + file;
    if (QFile::exists(uiPath))
    {
        return uiPath;
    }

    const QString shipsPath = ":/ships/" + file;
    if (QFile::exists(shipsPath))
    {
        return shipsPath;
    }

    return {};
}

QPixmap CardWidget::trimTransparentMargins(const QPixmap& source)
{
    if (source.isNull())
    {
        return {};
    }

    const QImage img = source.toImage().convertToFormat(QImage::Format_ARGB32);
    int minX = img.width();
    int minY = img.height();
    int maxX = -1;
    int maxY = -1;

    for (int y = 0; y < img.height(); ++y)
    {
        const auto* row = reinterpret_cast<const QRgb*>(img.constScanLine(y));
        for (int x = 0; x < img.width(); ++x)
        {
            if (qAlpha(row[x]) > 0)
            {
                minX = std::min(minX, x);
                minY = std::min(minY, y);
                maxX = std::max(maxX, x);
                maxY = std::max(maxY, y);
            }
        }
    }

    if (maxX < minX || maxY < minY)
    {
        return source;
    }

    return QPixmap::fromImage(img.copy(minX, minY, maxX - minX + 1, maxY - minY + 1));
}
