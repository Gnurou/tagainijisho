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

#ifndef __GUI_KANJI_RESULTS_VIEW_H
#define __GUI_KANJI_RESULTS_VIEW_H

#include "gui/ScrollBarSmoothScroller.h"

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QWheelEvent>

class QGraphicsSimpleTextItem;

/**
 * A horizontally-scrollable results view designed to display kanji
 * in an easily selectable way.
 */
class KanjiResultsView : public QGraphicsView {
    Q_OBJECT
  private:
    QGraphicsScene _scene;
    QList<QGraphicsSimpleTextItem *> items;
    ScrollBarSmoothScroller _smoothScroller;
    QFont kanjiFont;

  protected slots:
    void onSelectionChanged();
    void wheelEvent(QWheelEvent *event) override;

  public:
    KanjiResultsView(QWidget *parent = nullptr);
    QSize sizeHint() const override;
    void clear();
    QGraphicsScene *scene() { return &_scene; }

  public slots:
    void addItem(const QString &kanji);
    void startReceive();
    void endReceive();

  signals:
    void kanjiSelected(const QString &kanji);
};

#endif
