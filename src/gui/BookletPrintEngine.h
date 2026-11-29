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

#ifndef __GUI_BOOKLETPRINTENGINE_H_
#define __GUI_BOOKLETPRINTENGINE_H_

#include <QPrintEngine>

#include "gui/ProxyPaintEngine.h"

class BookletPrintEngine : public QPrintEngine, public ProxyPaintEngine {
  private:
    QPrinter *_printer;
    QPrintEngine *_engine;
    int _pageCpt;

    qreal _subPageWidth;
    qreal _subPageHeight;
    qreal _subPageScaleFactor;
    qreal _xDecay;
    qreal _yDecay;

  protected:
    void resetPainter();
    void setupPainterForPage(int pageNbr);
    void drawPageLayout();

  public:
    BookletPrintEngine(QPrinter *printer);
    ~BookletPrintEngine() override;

    bool abort() override;
    int metric(QPaintDevice::PaintDeviceMetric id) const override;
    bool newPage() override;
    QPrinter::PrinterState printerState() const override;
    QVariant property(PrintEnginePropertyKey key) const override;
    void setProperty(PrintEnginePropertyKey key, const QVariant &value) override;

    bool begin(QPaintDevice *pdev) override;
    bool end() override;
};

#endif
