#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QVBoxLayout>
#include <QMouseEvent>
#include <QPainter>
#include <cmath>

static const double POINT_RADIUS = 6.0;

class PointItem : public QGraphicsEllipseItem
{
public:
    PointItem(int index, MainWindow *mw)
        : QGraphicsEllipseItem(-POINT_RADIUS, -POINT_RADIUS, 2 * POINT_RADIUS, 2 * POINT_RADIUS),
        m_index(index), m_mw(mw)
    {
        setFlag(ItemIsMovable, true);
        setFlag(ItemSendsGeometryChanges, true);
        setPen(QPen(Qt::black));
        setBrush(QBrush(Qt::blue));
    }

protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override
    {
        if (change == ItemPositionHasChanged && m_mw) {
            m_mw->onPointMoved(m_index);
        }
        return QGraphicsEllipseItem::itemChange(change, value);
    }

private:
    int m_index;
    MainWindow *m_mw;
};

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);

    view = new QGraphicsView(this);
    layout->addWidget(view);

    checkOnline = new QCheckBox("Онлайн-пересчёт", this);
    checkOnline->setChecked(true);
    layout->addWidget(checkOnline);

    labelAnswer = new QLabel("Ответ: —", this);
    layout->addWidget(labelAnswer);

    setCentralWidget(central);

    scene = new QGraphicsScene(this);
    scene->setSceneRect(-300, -200, 600, 400);
    view->setScene(scene);
    view->setRenderHint(QPainter::Antialiasing);

    view->viewport()->installEventFilter(this);

    connect(checkOnline, &QCheckBox::toggled, this, &MainWindow::onOnlineToggled);
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == view->viewport() && event->type() == QEvent::MouseButtonPress) {
        auto *me = static_cast<QMouseEvent*>(event);
        if (me->button() == Qt::LeftButton) {
            if (clickStage < 3) {
                QPointF scenePos = view->mapToScene(me->pos());
                addPoint(scenePos, clickStage);
                ++clickStage;
                if (clickStage == 3) {
                    recalc();
                }
            }
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::addPoint(const QPointF &pos, int index)
{
    auto *item = new PointItem(index, this);
    item->setPos(pos);
    scene->addItem(item);

    QString textStr = (index == 0 ? "A" : index == 1 ? "B" : "P");
    auto *text = new QGraphicsTextItem(textStr);
    text->setParentItem(item);
    text->setPos(10, -22);

    if (index == 0) { ptA = item; lblA = text; }
    else if (index == 1) { ptB = item; lblB = text; }
    else { ptP = item; lblP = text; }

    if (ptA && ptB && !segAB) {
        segAB = scene->addLine(QLineF(ptA->pos(), ptB->pos()), QPen(Qt::black, 2));
        segAB->setZValue(-1);
    }
}

void MainWindow::onPointMoved(int index)
{
    Q_UNUSED(index);
    updateSegment();
    if (onlineRecalc && ptA && ptB && ptP) {
        recalc();
    }
}

void MainWindow::updateSegment()
{
    if (ptA && ptB && segAB) {
        segAB->setLine(QLineF(ptA->pos(), ptB->pos()));
    }
}

int MainWindow::predicate(const QPointF &A, const QPointF &B, const QPointF &P) const
{
    QPointF a = toMath(A);
    QPointF b = toMath(B);
    QPointF p = toMath(P);

    double cross = (b.x() - a.x()) * (p.y() - a.y())
                   - (b.y() - a.y()) * (p.x() - a.x());

    double len = std::hypot(b.x() - a.x(), b.y() - a.y());
    const double EPS = 1e-6;

    if (std::fabs(cross) < EPS * (len + 1.0)) return 0;
    return cross > 0 ? 1 : -1;
}

QPointF MainWindow::toMath(const QPointF &p) const
{
    return QPointF(p.x(), -p.y());
}

void MainWindow::setPointColor(QGraphicsEllipseItem *item, const QColor &c)
{
    if (item) item->setBrush(QBrush(c));
}

void MainWindow::recalc()
{
    if (!ptA || !ptB || !ptP) return;

    int ans = predicate(ptA->pos(), ptB->pos(), ptP->pos());

    QColor color;
    QString text;
    if (ans == 1) {
        color = Qt::green;
        text = "1";
    } else if (ans == -1) {
        color = Qt::red;
        text = "−1";
    } else {
        color = Qt::yellow;
        text = "0";
    }

    setPointColor(ptP, color);
    labelAnswer->setText("Ответ: " + text);
}

void MainWindow::onOnlineToggled(bool checked)
{
    onlineRecalc = checked;
    if (onlineRecalc) recalc();
}