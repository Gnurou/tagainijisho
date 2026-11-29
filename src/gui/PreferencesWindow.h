/*
 *  Copyright (C) 2009,2010  Alexandre Courbot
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

#ifndef __GUI_PREFERENCESWINDOW_H_
#define __GUI_PREFERENCESWINDOW_H_

#include "core/Preferences.h"
#include "gui/DetailedView.h"
#include "gui/EntryDelegate.h"
#include "gui/EntryListView.h"
#include "gui/ResultsList.h"
#include "gui/ResultsView.h"
#include "gui/ui_DetailedViewPreferences.h"
#include "gui/ui_EntryDelegatePreferences.h"
#include "gui/ui_GeneralPreferences.h"
#include "gui/ui_PreferencesWindow.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QLabel>
#include <QListWidget>
#include <QRadioButton>
#include <QSlider>
#include <QSpinBox>
#include <QStackedLayout>
#include <QTabWidget>
#include <QTextBrowser>

class PreferencesWindowCategory : public QWidget {
    Q_OBJECT
  private:
    const QString _name;

  public slots:
    virtual void applySettings() {};
    virtual void refresh() {};
    virtual void updateUI() {}

  public:
    PreferencesWindowCategory(const QString &name, QWidget *parent = nullptr);
    const QString &name() const { return _name; }
};

class PreferencesWindow : public QDialog, private Ui::PreferencesWindow {
    Q_OBJECT
  private:
    static QList<const QMetaObject *> _pluginPanels;

  private slots:
    void applySettings();

  public:
    PreferencesWindow(QWidget *parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags());
    void addCategory(PreferencesWindowCategory *category);

    static void addPanel(const QMetaObject *panel) { _pluginPanels << panel; }
    static void removePanel(const QMetaObject *panel) { _pluginPanels.removeAll(panel); }
};

class PreferencesFontChooser;

class GeneralPreferences : public PreferencesWindowCategory, private Ui::GeneralPreferences {
    Q_OBJECT
  private:
    // Default font
    PreferencesFontChooser *fontChooser;
    static const QList<QPair<QString, QString>> langs;

  public slots:
    void applySettings() override;
    void refresh() override;

    void onCheckUpdatesChecked(int checked);
    void updateNextCheckLabel();

  public:
    GeneralPreferences(QWidget *parent = nullptr);
};

class EntryDelegatePreferences : public QWidget, private Ui::EntryDelegatePreferences {
    Q_OBJECT
  private:
    EntryDelegateLayout *_delegateLayout;
    PreferencesFontChooser *romajifontChooser;
    PreferencesFontChooser *kanafontChooser;
    PreferencesFontChooser *kanjifontChooser;
    PreferenceItem<int> *_twoLinesPref;
    PreferenceItem<QString> *_defaultFontPref;
    PreferenceItem<QString> *_kanjiFontPref;
    PreferenceItem<QString> *_kanaFontPref;

    void applyFontSetting(PreferencesFontChooser *fontChooser, PreferenceItem<QString> *prefItem,
                          const EntryDelegateLayout::FontRole fontRole);

  protected slots:
    void setKanjiFont(const QFont &font);
    void setKanaFont(const QFont &font);
    void setTextFont(const QFont &font);
    void setOneLineDisplay();
    void setTwoLinesDisplay();

  public:
    EntryDelegatePreferences(QWidget *parent = nullptr);
    /**
     * Sets which preferences are changed by this preferences instance. This
     * method MUST be called before any call to refresh or whatever else
     * is performed!
     */
    void setPrefsToWatch(PreferenceItem<int> *twoLinesPref,
                         PreferenceItem<QString> *defaultFontPref,
                         PreferenceItem<QString> *kanjiFontPref,
                         PreferenceItem<QString> *kanaFontPref);
    EntryDelegateLayout *delegateLayout() { return _delegateLayout; }

    void applySettings();
    void refresh();
};

#include "gui/ui_ResultsViewPreferences.h"

class ResultsViewPreferences : public PreferencesWindowCategory,
                               private Ui::ResultsViewPreferences {
    Q_OBJECT
  private:
    ResultsList *_list;
    ResultsView *_view;

  protected slots:
    void onSmoothScrollingToggled(bool value) { _view->setSmoothScrolling(value); }

  public slots:
    void applySettings() override;
    void refresh() override;

  public:
    ResultsViewPreferences(QWidget *parent = nullptr);
};

#include "gui/ui_ListsViewPreferences.h"

class ListsViewPreferences : public PreferencesWindowCategory, private Ui::ListsViewPreferences {
    Q_OBJECT
  private:
    ResultsList *_list;
    EntryListView *_view;

  protected slots:
    void onSmoothScrollingToggled(bool value) { _view->setSmoothScrolling(value); }

  public:
    ListsViewPreferences(QWidget *parent = nullptr);

  public slots:
    void applySettings() override;
    void refresh() override;
};

class PreferencesDetailedViewExample : public DetailedView {
    Q_OBJECT
  public:
    PreferencesDetailedViewExample(QWidget *parent = nullptr);

  public slots:
    void redrawKanasHeader(const QFont &font);
    void redrawKanjisHeader(const QFont &font);
    void redrawKanas(const QFont &font);
    void redrawKanjis(const QFont &font);
    void redrawRomajis(const QFont &font);
};

class DetailedViewPreferences : public PreferencesWindowCategory,
                                private Ui::DetailedViewPreferences {
    Q_OBJECT
  private:
    PreferencesFontChooser *romajifontChooser;
    PreferencesFontChooser *kanaHeaderfontChooser;
    PreferencesFontChooser *kanjiHeaderfontChooser;
    PreferencesFontChooser *kanjifontChooser;
    PreferencesFontChooser *kanafontChooser;
    PreferencesDetailedViewExample *detailedExample;

    void applyFontSetting(PreferencesFontChooser *fontChooser, PreferenceItem<QString> *prefItem,
                          const DetailedViewFonts::FontRole fontRole);

  protected slots:
    void onSmoothScrollingToggled(bool value) { this->detailedExample->setSmoothScrolling(value); }

  public slots:
    void applySettings() override;
    void refresh() override;
    void updateUI() override;

  public:
    DetailedViewPreferences(QWidget *parent = nullptr);
};

#include "gui/ui_DataPreferences.h"
class DataPreferences : public PreferencesWindowCategory, private Ui::DataPreferences {
    Q_OBJECT
  protected slots:
    void onWipeUserDataButtonPushed();

  public:
    DataPreferences(QWidget *parent = nullptr);
};

class QGridLayout;
class PreferencesFontChooser : public QWidget {
    Q_OBJECT
  private:
    QFont _defaultFont;
    QFont _font;
    QCheckBox *_default;
    QPushButton *_fontButton;

  private slots:
    void changeFont();
    void defaultChanged(int state);
    void checkDefaultState(const QFont &font);

  public:
    PreferencesFontChooser(const QString &whatFor, const QFont &defaultFont = QFont(),
                           QWidget *parent = nullptr);
    const QFont &font() const { return _font; }
    void setFont(const QFont &f);
    void setDefault(bool def) { _default->setChecked(def); }
    bool isDefault() const { return _default->isChecked(); }

  signals:
    void fontChanged(const QFont &font);
};

#endif
