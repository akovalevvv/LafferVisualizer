#include <QApplication>
#include <QWidget>
#include <QPainter>
#include <QSlider>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QPen>
#include <QPainterPath>

#include "laffer.h"

using namespace std;

class PlotWidget : public QWidget
{
private:
    double B = 1000;
    double k = 2;
    double taxRate = 0.33;

public:
    PlotWidget(QWidget* parent = nullptr)
        : QWidget(parent)
    {
        setMinimumSize(500, 350);
    }

    void setParameters(double base, double elasticity, double rate)
    {
        B = base;
        k = elasticity;
        taxRate = rate;

        update();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);

        painter.setRenderHint(QPainter::Antialiasing);

        painter.fillRect(rect(), Qt::white);

        QRectF graph(75, 25, width() - 105, height() - 85);

        if (graph.width() <= 0 || graph.height() <= 0)
            return;

        double maxRevenue = calculateMaxRevenue(B, k);
        double maxY = maxRevenue * 1.2;

        painter.setPen(QPen(Qt::lightGray, 1));

        for (int i = 0; i <= 5; i++)
        {
            double y = graph.bottom() -
                       i * graph.height() / 5.0;

            painter.drawLine(
                QPointF(graph.left(), y),
                QPointF(graph.right(), y)
                );

            double value = maxY * i / 5.0;

            painter.setPen(Qt::black);

            painter.drawText(
                QRectF(5, y - 10, 60, 20),
                Qt::AlignRight | Qt::AlignVCenter,
                QString::number(value, 'f', 0)
                );

            painter.setPen(QPen(Qt::lightGray, 1));
        }

        for (int i = 0; i <= 5; i++)
        {
            double x = graph.left() +
                       i * graph.width() / 5.0;

            painter.drawLine(
                QPointF(x, graph.top()),
                QPointF(x, graph.bottom())
                );

            painter.setPen(Qt::black);

            painter.drawText(
                QRectF(x - 25, graph.bottom() + 5, 50, 20),
                Qt::AlignCenter,
                QString::number(i * 20) + "%"
                );

            painter.setPen(QPen(Qt::lightGray, 1));
        }

        painter.setPen(QPen(Qt::black, 2));

        painter.drawLine(
            graph.bottomLeft(),
            graph.bottomRight()
            );

        painter.drawLine(
            graph.bottomLeft(),
            graph.topLeft()
            );

        painter.drawText(
            QRectF(graph.left(), height() - 25,
                   graph.width(), 20),
            Qt::AlignCenter,
            "Налоговая ставка (%)"
            );

        QPainterPath path;

        for (int i = 0; i <= 200; i++)
        {
            double t = i / 200.0;

            double revenue =
                calculateRevenue(B, t, k);

            double x = graph.left() +
                       t * graph.width();

            double y = graph.bottom() -
                       (revenue / maxY) * graph.height();

            if (i == 0)
                path.moveTo(x, y);
            else
                path.lineTo(x, y);
        }

        painter.setPen(QPen(QColor(30, 100, 220), 3));
        painter.drawPath(path);

        double currentRevenue =
            calculateRevenue(B, taxRate, k);

        double pointX = graph.left() +
                        taxRate * graph.width();

        double pointY = graph.bottom() -
                        (currentRevenue / maxY) * graph.height();

        painter.setPen(QPen(Qt::red, 2));
        painter.setBrush(Qt::red);

        painter.drawEllipse(
            QPointF(pointX, pointY), 5, 5
            );

        double optimalRate = calculateOptimalRate(k);

        double optimalX = graph.left() +
                          optimalRate * graph.width();

        double optimalY = graph.bottom() -
                          (maxRevenue / maxY) * graph.height();

        painter.setPen(QPen(Qt::darkGreen, 2));
        painter.setBrush(Qt::darkGreen);

        painter.drawEllipse(
            QPointF(optimalX, optimalY), 5, 5
            );

        painter.setPen(Qt::red);

        painter.drawText(
            QPointF(pointX + 8, pointY - 8),
            "Текущая ставка"
            );

        painter.setPen(Qt::darkGreen);

        painter.drawText(
            QPointF(optimalX + 8, optimalY - 20),
            "Оптимум"
            );
    }
};

class Window1 : public QWidget
{
private:
    QSlider* baseSlider;
    QSlider* elasticitySlider;
    QSlider* rateSlider;

    QLabel* baseLabel;
    QLabel* elasticityLabel;
    QLabel* rateLabel;

    QLabel* revenueLabel;
    QLabel* optimalLabel;

    PlotWidget* plot;

public:
    Window1()
    {
        setWindowTitle("Визуализатор кривой Лаффера");
        resize(900, 650);

        baseSlider = new QSlider(Qt::Horizontal);
        baseSlider->setRange(100, 5000);
        baseSlider->setValue(1000);

        elasticitySlider = new QSlider(Qt::Horizontal);
        elasticitySlider->setRange(1, 10);
        elasticitySlider->setValue(2);

        rateSlider = new QSlider(Qt::Horizontal);
        rateSlider->setRange(0, 100);
        rateSlider->setValue(33);

        baseLabel = new QLabel;
        elasticityLabel = new QLabel;
        rateLabel = new QLabel;

        revenueLabel = new QLabel;
        optimalLabel = new QLabel;

        plot = new PlotWidget;

        QVBoxLayout* mainLayout = new QVBoxLayout(this);

        QLabel* title = new QLabel(
            "Визуализатор кривой Лаффера"
            );

        title->setStyleSheet(
            "font-size: 20px; font-weight: bold;"
            );

        mainLayout->addWidget(title);

        QGroupBox* controls = new QGroupBox(
            "Параметры модели"
            );

        QFormLayout* form = new QFormLayout(controls);

        QHBoxLayout* baseRow = new QHBoxLayout;
        baseRow->addWidget(baseSlider);
        baseRow->addWidget(baseLabel);

        form->addRow("Налоговая база (B):", baseRow);

        QHBoxLayout* elasticityRow = new QHBoxLayout;
        elasticityRow->addWidget(elasticitySlider);
        elasticityRow->addWidget(elasticityLabel);

        form->addRow("Эластичность (k):", elasticityRow);

        QHBoxLayout* rateRow = new QHBoxLayout;
        rateRow->addWidget(rateSlider);
        rateRow->addWidget(rateLabel);

        form->addRow("Налоговая ставка (t):", rateRow);

        mainLayout->addWidget(controls);

        QGroupBox* results = new QGroupBox(
            "Результаты расчета"
            );

        QVBoxLayout* resultLayout = new QVBoxLayout(results);

        resultLayout->addWidget(revenueLabel);
        resultLayout->addWidget(optimalLabel);

        mainLayout->addWidget(results);

        mainLayout->addWidget(plot, 1);

        connect(baseSlider, &QSlider::valueChanged,
                this, [this]() { updateValues(); });

        connect(elasticitySlider, &QSlider::valueChanged,
                this, [this]() { updateValues(); });

        connect(rateSlider, &QSlider::valueChanged,
                this, [this]() { updateValues(); });

        updateValues();
    }

private:
    void updateValues()
    {
        double B = baseSlider->value();
        double k = elasticitySlider->value();
        double t = rateSlider->value() / 100.0;

        double revenue = calculateRevenue(B, t, k);

        double optimalRate = calculateOptimalRate(k);

        double maxRevenue = calculateMaxRevenue(B, k);

        baseLabel->setText(QString::number(B));
        elasticityLabel->setText(QString::number(k));
        rateLabel->setText(QString::number(t * 100) + "%");

        revenueLabel->setText(
            "Текущие налоговые поступления: " +
            QString::number(revenue, 'f', 2)
            );

        optimalLabel->setText(
            "Оптимальная ставка: " +
            QString::number(optimalRate * 100, 'f', 2) +
            "% | Максимальные поступления: " +
            QString::number(maxRevenue, 'f', 2)
            );

        plot->setParameters(B, k, t);
    }
};

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    Window1 window;

    window.show();

    return app.exec();
}
