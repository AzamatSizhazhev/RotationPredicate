#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QGraphicsView>
#include <QCheckBox>
#include <QLabel>
#include <QPointF>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void onPointMoved(int index);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void onOnlineToggled(bool checked);

private:
    Ui::MainWindow *ui;

    QGraphicsView *view = nullptr;
    QCheckBox *checkOnline = nullptr;
    QLabel *labelAnswer = nullptr;
    QGraphicsScene *scene = nullptr;

    QGraphicsEllipseItem *ptA = nullptr;
    QGraphicsEllipseItem *ptB = nullptr;
    QGraphicsEllipseItem *ptP = nullptr;
    QGraphicsTextItem *lblA = nullptr;
    QGraphicsTextItem *lblB = nullptr;
    QGraphicsTextItem *lblP = nullptr;
    QGraphicsLineItem *segAB = nullptr;

    int clickStage = 0;
    bool onlineRecalc = true;

    void addPoint(const QPointF &pos, int index);
    void updateSegment();
    void recalc();
    int predicate(const QPointF &A, const QPointF &B, const QPointF &P) const;
    QPointF toMath(const QPointF &p) const;
    void setPointColor(QGraphicsEllipseItem *item, const QColor &c);
};

#endif