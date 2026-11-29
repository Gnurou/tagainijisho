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

#include <QApplication>
#include <QClipboard>

#include "gui/EditEntryNotesDialog.h"
#include "gui/SingleEntryView.h"
#include "gui/TagsDialogs.h"

SingleEntryView::SingleEntryView(QObject *parent) : EntryMenu(parent), _entry(nullptr) {
    connect(&copyWritingAction, &QAction::triggered, this, &SingleEntryView::copyWriting);
    connect(&copyReadingAction, &QAction::triggered, this, &SingleEntryView::copyReading);
    connect(&addToStudyAction, &QAction::triggered, this, &SingleEntryView::addToStudy);
    connect(&removeFromStudyAction, &QAction::triggered, this, &SingleEntryView::removeFromStudy);
    connect(&alreadyKnownAction, &QAction::triggered, this, &SingleEntryView::alreadyKnown);
    connect(&resetTrainingAction, &QAction::triggered, this, &SingleEntryView::resetTraining);
    connect(&setTagsAction, &QAction::triggered, this, &SingleEntryView::setTags);
    connect(&addTagsAction, &QAction::triggered, this, &SingleEntryView::addTags);
    connect(&setNotesAction, &QAction::triggered, this, &SingleEntryView::setNotes);
    connect(this, &EntryMenu::tagsHistorySelected, this, &SingleEntryView::setTagsFromHistory);
}

void SingleEntryView::setEntry(const EntryPointer &entry) {
    if (_entry)
        disconnect(_entry.data(), &Entry::entryChanged, this, &SingleEntryView::entryChanged);
    if (entry)
        connect(entry.data(), &Entry::entryChanged, this, &SingleEntryView::entryChanged);
    _entry = entry;
    updateStatus(_entry);
    emit entrySet(entry.data());
}

void SingleEntryView::copyWriting() {

    const QStringList &writings(entry()->writings());

    if (writings.isEmpty())
        return;

    QApplication::clipboard()->setText(writings[0]);
}

void SingleEntryView::copyReading() {
    const QStringList &readings(entry()->readings());

    if (readings.isEmpty())
        return;

    QApplication::clipboard()->setText(readings[0]);
}

void SingleEntryView::addToStudy() { entry()->addToTraining(); }

void SingleEntryView::removeFromStudy() { entry()->removeFromTraining(); }

void SingleEntryView::alreadyKnown() { entry()->setAlreadyKnown(); }

void SingleEntryView::resetTraining() { entry()->resetScore(); }

void SingleEntryView::setTags() {
    QList<EntryPointer> list;
    list << entry();
    TagsDialogs::setTagsDialog(list);
}

void SingleEntryView::addTags() {
    QList<EntryPointer> list;
    list << entry();
    TagsDialogs::addTagsDialog(list);
}

void SingleEntryView::setNotes() {
    EditEntryNotesDialog dialog(*entry());
    dialog.exec();
}

void SingleEntryView::updateMenuEntries() { EntryMenu::updateStatus(entry()); }

void SingleEntryView::setTagsFromHistory(const QStringList &tags) { entry()->addTags(tags); }
