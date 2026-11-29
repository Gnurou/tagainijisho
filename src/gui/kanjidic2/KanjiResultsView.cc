/*
 *  Copyright (C) 2010 Alexandre Courbot
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include <QScrollBar>
#include <QtDebug>

#include "core/kanjidic2/Kanjidic2Entry.h"
#include "gui/kanjidic2/KanjiResultsView.h"
#include "gui/kanjidic2/Kanjidic2EntryFormatter.h"

#include <QCoreApplication>
#include <QGraphicsSimpleTextItem>
#include <QGuiApplication>
#include <QToolTip>

#define KANJI_SIZE 50
#define PADDING 5

class QGraphicsSceneHoverEvent;

class KanjiGraphicsItem : public QGraphicsSimpleTextItem {
  public:
    KanjiGraphicsItem(const QString &chr, QGraphicsItem *parent)
        : QGraphicsSimpleTextItem(chr, parent) {
        setAcceptHoverEvents(true);
    }

    ~KanjiGraphicsItem() override = default;

  protected:
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override {
        Kanjidic2EntryFormatter::instance().showToolTip(KanjiEntryRef(text()).get(),
                                                        QCursor::pos());
    }

    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override { QToolTip::hideText(); }
};

KanjiResultsView::KanjiResultsView(QWidget *parent) : QGraphicsView(parent), _scene() {
    kanjiFont.setPixelSize(KANJI_SIZE);
    setScene(&_scene);
    setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Minimum);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);

    //	setSceneRect(-0xfffff, -0xfffff, 2 * 0xfffff, 2 * 0xfffff);
    setResizeAnchor(QGraphicsView::AnchorViewCenter);
    _smoothScroller.setScrollBar(horizontalScrollBar());

    connect(&_scene, &QGraphicsScene::selectionChanged, this,
            &KanjiResultsView::onSelectionChanged);
}

QSize KanjiResultsView::sizeHint() const {
    QFont font;
    font.setPixelSize(KANJI_SIZE);
    return QSize(QWidget::sizeHint().width(),
                 QFontMetrics(font).height() + horizontalScrollBar()->height());
}

#define ITEM_CENTER(item) (item->pos() + item->boundingRect().center())
#define ITEM_POSITION(x) (4 * PADDING + (x) * (KANJI_SIZE + PADDING))

void KanjiResultsView::onSelectionChanged() {
    QList<QGraphicsItem *> selection(_scene.selectedItems());
    if (selection.isEmpty())
        return;
    emit kanjiSelected(
        static_cast<QGraphicsSimpleTextItem *>(selection[selection.size() - 1])->text());
}

void KanjiResultsView::startReceive() { clear(); }

void KanjiResultsView::addItem(const QString &kanji) {
    QGraphicsSimpleTextItem *item = new KanjiGraphicsItem(kanji, nullptr);
    item->setFont(kanjiFont);
    item->setBrush(QGuiApplication::palette().brush(QPalette::ColorRole::WindowText));
    _scene.addItem(item);
    item->setPos(ITEM_POSITION(items.size()), 0);
    item->setFlags(QGraphicsItem::ItemIsSelectable);
    items << item;
}

void KanjiResultsView::endReceive() {
    _scene.setSceneRect(_scene.itemsBoundingRect());
    setSceneRect(_scene.itemsBoundingRect());
    if (!items.isEmpty())
        centerOn(0.0, ITEM_CENTER(items[0]).y());
}

void KanjiResultsView::clear() {
    _scene.clear();
    items.clear();
    // Used to reset the scrollbar
    setSceneRect(0, 0, 1, 1);
}

void KanjiResultsView::wheelEvent(QWheelEvent *event) {
    QCoreApplication::sendEvent(horizontalScrollBar(), event);
}
