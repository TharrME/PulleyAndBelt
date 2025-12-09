#include "pulleywidget.h"
#include <QPainter>
#include <QtMath>

PulleyWidget::PulleyWidget(QWidget *parent)
    : QWidget(parent)
    , m_d1(100.0), m_d2(200.0), m_distance(500.0), m_rpm1(0.0)
    , m_angle1(0.0)
{
    //60fps animation timer
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &PulleyWidget::animate);
    m_timer->start(16);

    //Background
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);
}

void PulleyWidget::updateParameters(double d1, double d2, double distance, double rpm1)
{
    m_d1 = d1;
    m_d2 = d2;
    m_distance = distance;
    m_rpm1 = rpm1;
    update(); //Redraw when parameters change
}

void PulleyWidget::animate()
{
    // Calculate rotation delta based on RPM
    // RPM = Revolutions per minute. Deg per sec = RPM * 6.
    // Deg per frame (assuming 16ms) = (RPM * 6) * 0.016
    if (m_rpm1 != 0) {
        double delta = (m_rpm1 * 6.0) * 0.016;
        m_angle1 += delta;
        if (m_angle1 >= 360.0) m_angle1 -= 360.0;
        update();
    }
}

void PulleyWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    //Geometry & Bounding Box Calculation
    double r1 = m_d1 / 2.0;
    double r2 = m_d2 / 2.0;

    // The system is defined with (0,0) being the midpoint of the distance.
    // Left Pulley Center: (-m_distance/2, 0)
    // Right Pulley Center: (m_distance/2, 0)

    // Calculate visual boundaries
    double leftBound  = (-m_distance / 2.0) - r1;
    double rightBound = (m_distance / 2.0) + r2;
    double topBound   = -qMax(r1, r2);
    double botBound   = qMax(r1, r2);

    double contentWidth = rightBound - leftBound;
    double contentHeight = botBound - topBound;

    //Scaling Setup
    //Add 10% padding
    double padding = 1.1;

    //Prevent division by zero
    if (contentWidth < 1.0) contentWidth = 100.0;
    if (contentHeight < 1.0) contentHeight = 100.0;

    double scaleX = width() / (contentWidth * padding);
    double scaleY = height() / (contentHeight * padding);
    double scale = qMin(scaleX, scaleY);

    //Transformation
    //Move painter origin to the center of the widget
    painter.translate(width() / 2.0, height() / 2.0);

    //Apply scale
    painter.scale(scale, scale);

    // Correction offset
    double visualCenterX = (leftBound + rightBound) / 2.0;
    painter.translate(-visualCenterX, 0);

    //Draw Geometry
    //Centers of pulleys
    QPointF c1(-m_distance / 2.0, 0);
    QPointF c2(m_distance / 2.0, 0);

    //Belt tangent (open belt)
    double val = (r2 - r1) / m_distance;
    // Clamp value to -1 to 1
    if (val > 1.0) val = 1.0;
    if (val < -1.0) val = -1.0;

    double alpha = asin(val);

    //Tangent points
    QPointF p1_top(c1.x() - r1 * sin(alpha), c1.y() - r1 * cos(alpha));
    QPointF p2_top(c2.x() - r2 * sin(alpha), c2.y() - r2 * cos(alpha));
    QPointF p1_bot(c1.x() - r1 * sin(alpha), c1.y() + r1 * cos(alpha));
    QPointF p2_bot(c2.x() - r2 * sin(alpha), c2.y() + r2 * cos(alpha));

    //Draw belt
    painter.setPen(QPen(QColor(80, 80, 80), 3 / scale));
    painter.setBrush(Qt::NoBrush);
    painter.drawLine(p1_top, p2_top);
    painter.drawLine(p1_bot, p2_bot);

    //Draw pulleys
    painter.setPen(QPen(Qt::black, 2 / scale));
    painter.setBrush(QColor(200, 200, 200));
    painter.drawEllipse(c1, r1, r1);
    painter.drawEllipse(c2, r2, r2);

    //Draw spokes (animation)
    painter.setPen(QPen(Qt::black, 1 / scale));

    //Pulley 1 rotation
    painter.save();
    painter.translate(c1);
    painter.rotate(m_angle1);
    painter.drawLine(0, 0, r1, 0);
    painter.drawLine(0, 0, -r1, 0);
    painter.drawLine(0, 0, 0, r1);
    painter.drawLine(0, 0, 0, -r1);
    painter.restore();

    //Pulley 2 rotation
    double rpm2 = m_rpm1 * (m_d1 / m_d2);

    //Ratio applies to total angle
    double angle2 = m_angle1 * (m_d1 / m_d2);

    painter.save();
    painter.translate(c2);
    painter.rotate(angle2);
    painter.drawLine(0, 0, r2, 0);
    painter.drawLine(0, 0, -r2, 0);
    painter.drawLine(0, 0, 0, r2);
    painter.drawLine(0, 0, 0, -r2);
    painter.restore();
}
