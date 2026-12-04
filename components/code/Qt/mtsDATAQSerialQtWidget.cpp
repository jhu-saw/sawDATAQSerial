// SPDX-License-Identifier: MIT OR LicenseRef-CISST
// Copyright (c) 2016-2019 Johns Hopkins University

// system include
#include <iostream>

// Qt include
#include <QMessageBox>
#include <QCloseEvent>
#include <QCoreApplication>

// cisst
#include <cisstMultiTask/mtsInterfaceRequired.h>

#include <cisstMultiTask/mtsIntervalStatisticsQtWidget.h>
#include <cisstParameterTypes/prmInputDataQtWidget.h>

#include <sawDATAQSerial/mtsDATAQSerialQtWidget.h>

CMN_IMPLEMENT_SERVICES(mtsDATAQSerialQtWidget);

mtsDATAQSerialQtWidget::mtsDATAQSerialQtWidget(const std::string & componentName, double periodInSeconds):
    mtsComponent(componentName),
    TimerPeriodInMilliseconds(periodInSeconds * 1000) // Qt timers are in milliseconds
{
    mtsInterfaceRequired * interfaceRequired = AddInterfaceRequired("DAQ");
    if (interfaceRequired) {
        interfaceRequired->AddFunction("GetInputs", DAQ.GetInputs);
        interfaceRequired->AddFunction("GetPeriodStatistics", GetPeriodStatistics);
    }
}

void mtsDATAQSerialQtWidget::Configure(const std::string & filename)
{
    CMN_LOG_CLASS_INIT_VERBOSE << "Configure: " << filename << std::endl;
}

void mtsDATAQSerialQtWidget::Startup(void)
{
    setupUi();
    startTimer(TimerPeriodInMilliseconds);
    if (!parent()) {
        show();
    }
}

void mtsDATAQSerialQtWidget::Cleanup(void)
{
    this->hide();
    CMN_LOG_CLASS_INIT_VERBOSE << "Cleanup" << std::endl;
}


void mtsDATAQSerialQtWidget::closeEvent(QCloseEvent * event)
{
    int answer = QMessageBox::warning(this, tr("mtsDATAQSerialQtWidget"),
                                      tr("Do you really want to quit this application?"),
                                      QMessageBox::No | QMessageBox::Yes);
    if (answer == QMessageBox::Yes) {
        event->accept();
        QCoreApplication::exit();
    } else {
        event->ignore();
    }
}

void mtsDATAQSerialQtWidget::timerEvent(QTimerEvent * CMN_UNUSED(event))
{
    // make sure we should update the display
    if (this->isHidden()) {
        return;
    }

    // retrieve transformations
    DAQ.GetInputs(DAQ.Inputs);
    QPInputData->SetValue(DAQ.Inputs);

    // update timing
    GetPeriodStatistics(IntervalStatistics);
    QMIntervalStatistics->SetValue(IntervalStatistics);
}


void mtsDATAQSerialQtWidget::setupUi(void)
{
    // ---- data tab
    QPInputData = new prmInputDataQtWidget();
    this->addTab(QPInputData, "Data");

    // ---- timing tab
    QMIntervalStatistics = new mtsIntervalStatisticsQtWidget();
    this->addTab(QMIntervalStatistics, "Timing");
}
