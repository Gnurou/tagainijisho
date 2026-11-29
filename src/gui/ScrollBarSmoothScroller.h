

#ifndef __SCROLLBAR_SMOOTH_SCROLLER_H
#define __SCROLLBAR_SMOOTH_SCROLLER_H

#include <QEvent>
#include <QObject>
#include <QScrollBar>
#include <QTimer>

class ScrollBarSmoothScroller : public QObject {
    Q_OBJECT
  private:
    QTimer _timer;
    QScrollBar *_scrollee;
    int _destination;
    int _delta;

  private slots:
    void onScrollBarAction(int action);
    void updateAnimationState();

  protected:
    /// Used to process scroll events on the scrollbar
    bool eventFilter(QObject *watched, QEvent *event) override;

  public:
    ScrollBarSmoothScroller(QObject *parent = nullptr);
    ScrollBarSmoothScroller(QScrollBar *bar, QObject *parent = nullptr);
    void setScrollBar(QScrollBar *bar);
    QScrollBar *scrollBar() const { return _scrollee; }
};

#endif
