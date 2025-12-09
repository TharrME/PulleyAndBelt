#ifndef PULLEYWIDGET_H
#define PULLEYWIDGET_H

#include <QWidget>
#include <QTimer>

class PulleyWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PulleyWidget(QWidget *parent = nullptr);

    void updateParameters(double d1, double d2, double distance, double rpm1);

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void animate();

private:
    double m_d1;
    double m_d2;
    double m_distance;
    double m_rpm1;

    // Animation state
    double m_angle1; // Current rotation angle of pulley 1
    QTimer *m_timer;
};

#endif // PULLEYWIDGET_H
