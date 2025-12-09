#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QtMath>
#include <QResizeEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Setup
    m_pulleyDisplay = new PulleyWidget(this);

    // Initial Position
    m_pulleyDisplay->setGeometry(ui->label->geometry());

    // Hide placeholder
    ui->label->setVisible(false);

    ui->doubleSpinBox->setRange(1.0, 10000.0);
    ui->doubleSpinBox_2->setRange(1.0, 10000.0);
    ui->doubleSpinBox_3->setRange(1.0, 50000.0);
    ui->doubleSpinBox_4->setRange(0.0, 50000.0);

    ui->doubleSpinBox->setValue(64.0);
    ui->doubleSpinBox_2->setValue(128.0);
    ui->doubleSpinBox_3->setValue(256.0);
    ui->doubleSpinBox_4->setValue(512.0);

    connect(ui->doubleSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::performCalculation);
    connect(ui->doubleSpinBox_2, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::performCalculation);
    connect(ui->doubleSpinBox_3, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::performCalculation);
    connect(ui->doubleSpinBox_4, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::performCalculation);

    performCalculation();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    if (m_pulleyDisplay && ui->label) {
        m_pulleyDisplay->setGeometry(ui->label->geometry());
    }
}

void MainWindow::on_pushButton_clicked()
{
    performCalculation();
}

void MainWindow::performCalculation()
{
    double d1   = ui->doubleSpinBox->value();
    double d2   = ui->doubleSpinBox_2->value();
    double c    = ui->doubleSpinBox_3->value();
    double rpm1 = ui->doubleSpinBox_4->value();

    if (d1 <= 0 || d2 <= 0 || c <= 0) {
        ui->textBrowser_3->setHtml("<h3>Invalid Input</h3>");
        return;
    }

    if(m_pulleyDisplay) {
        m_pulleyDisplay->updateParameters(d1, d2, c, rpm1);
    }

    double ratio = d2 / d1;
    double rpm2 = (rpm1 * d1) / d2;
    double beltSpeed = (M_PI * d1 * rpm1) / (60.0 * 1000.0);
    double gap = c - (d1 / 2.0) - (d2 / 2.0);

    // Belt Length (Open Belt Formula)
    double term1 = 2.0 * c;
    double term2 = (M_PI / 2.0) * (d2 + d1);
    double term3 = qPow((d2 - d1), 2) / (4.0 * c);
    double beltLength = term1 + term2 + term3;

    QString html = QString(
                       "<h2>Calculation Results</h2>"
                       "<hr>"
                       "<p><b>Belt Length:</b> %1 mm</p>"
                       "<p><b>Ratio:</b> 1 : %2</p>"
                       "<p><b>RPM Pulley 2:</b> %3</p>"
                       "<p><b>Belt Speed:</b> %4 m/s</p>"
                       "<p><b>Pulley Gap:</b> %5 mm</p>"
                       ).arg(beltLength, 0, 'f', 2)
                       .arg(ratio, 0, 'f', 2)
                       .arg(rpm2, 0, 'f', 2)
                       .arg(beltSpeed, 0, 'f', 2)
                       .arg(gap, 0, 'f', 2);

    ui->textBrowser_3->setHtml(html);
}

void MainWindow::on_pushButton_2_clicked()
{
    QString pseudo = R"(<pre>
<b>Algorithm: Pulley System</b>
1. Read inputs (d1, d2, distance, rpm1)
2. Calculate ratio = d2 / d1
3. Calculate RPM pulley 2 = rpm1 / ratio
4. Calculate belt speed = (PI * d1 * rpm1) / 60000
5. Calculate belt length = 2*C + 1.57*(d1+d2) + (d2-d1)^2/(4*C)
6. Draw animation:
   - Scale canvas to fit (d1+d2+distance)
   - Draw Circle 1 at (-dist/2, 0)
   - Draw Circle 2 at (dist/2, 0)
   - Calculate tangent points for belt
   - Draw connecting lines
</pre>)";
    ui->textBrowser_2->setHtml(pseudo);
}
