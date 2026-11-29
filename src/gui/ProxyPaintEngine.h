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

#ifndef __GUI_PROXYPAINTENGINE_H_
#define __GUI_PROXYPAINTENGINE_H_

#include <QPaintEngine>
#include <QPainter>

/**
 * A proxy paint engine that applies some transformations before painting.
 *
 * It uses a local QPainter that applies transformations to drawing operations
 * before playing them on a QPaintDevice.
 */
class ProxyPaintEngine : public QPaintEngine {
  protected:
    QPaintDevice *_target;
    QPainter _painter;

  public:
    ProxyPaintEngine(QPaintDevice *target);
    ~ProxyPaintEngine() override;

    QPainter *proxyPainter() { return &_painter; }

    bool begin(QPaintDevice *pdev) override;
    bool end() override;

    void drawImage(const QRectF &rectangle, const QImage &image, const QRectF &sr,
                   Qt::ImageConversionFlags flags = Qt::AutoColor) override;
    void drawPixmap(const QRectF &r, const QPixmap &pm, const QRectF &sr) override;
    void drawPath(const QPainterPath &path) override;
    void drawPoints(const QPointF *points, int pointCount) override;
    void drawPolygon(const QPointF *points, int pointCount, PolygonDrawMode mode) override;
    void drawTextItem(const QPointF &p, const QTextItem &textItem) override;
    void drawTiledPixmap(const QRectF &rect, const QPixmap &pixmap, const QPointF &p) override;
    Type type() const override;
    void updateState(const QPaintEngineState &state) override;
};

#endif
