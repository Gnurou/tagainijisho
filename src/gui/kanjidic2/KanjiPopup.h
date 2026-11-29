/*
 *  Copyright (C) 2008  Alexandre Courbot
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

#ifndef __GUI_KANJI_POPUP_H
#define __GUI_KANJI_POPUP_H

#include <QFrame>
#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QLabel>
#include <QList>
#include <QPushButton>
#include <QToolButton>

#include "core/kanjidic2/Kanjidic2Entry.h"
#include "gui/AbstractHistory.h"
#include "gui/SingleEntryView.h"
#include "gui/kanjidic2/KanjiPlayer.h"

class KanjiComponentWidget : public QWidget {
    Q_OBJECT
  private:
    const KanjiComponent *_component;
    ConstKanjidic2EntryPointer _kanji;

  protected:
    void paintEvent(QPaintEvent *event) override;

  public:
    KanjiComponentWidget(QWidget *parent = nullptr);
    QSize sizeHint() const override;
    void setComponent(const KanjiComponent *component);
    const KanjiComponent *component() const { return _component; }
    const ConstKanjidic2EntryPointer &kanji() const { return _kanji; }
};

#include "gui/kanjidic2/ui_KanjiPopup.h"

class KanjiPopup : public QFrame, public Ui::KanjiPopup {
    Q_OBJECT
  private:
    AbstractHistory<QString, QList<QString>> _history;
    SingleEntryView entryView;
    QPoint dragPos;

    void setComponentsLabelText(int highlightPos = -1);

  protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

  private slots:
    void showKanji(const Kanjidic2EntryPointer &entry);
    void onOpenClick();
    void onPreviousClick();
    void onNextClick();
    void onComponentHighlighted(const KanjiComponent *component);
    void onComponentUnHighlighted();
    void onComponentClicked(const KanjiComponent *component);

    void onComponentLinkHovered(const QString &link);
    void onComponentLinkActivated(const QString &link);

  public:
    KanjiPopup(QWidget *parent = nullptr);
    ~KanjiPopup() override;

    void display(const Kanjidic2EntryPointer &entry);

    static PreferenceItem<int> historySize;
    static PreferenceItem<int> animationSize;
    static PreferenceItem<bool> autoStartAnim;

  public slots:
    void updateInfo();

  signals:
    void requestDisplay(const EntryPointer &);
};

#endif
