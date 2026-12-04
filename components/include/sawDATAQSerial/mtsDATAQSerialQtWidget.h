// SPDX-License-Identifier: MIT OR LicenseRef-CISST
// Copyright (c) 2016-2019 Johns Hopkins University

#ifndef _mtsDATAQSerialQtWidget_h
#define _mtsDATAQSerialQtWidget_h

#include <cisstMultiTask/mtsComponent.h>
#include <cisstMultiTask/mtsIntervalStatistics.h>
#include <cisstParameterTypes/prmInputData.h>

#include <QTabWidget>

// Always include last
#include <sawDATAQSerial/sawDATAQSerialQtExport.h>

class mtsIntervalStatisticsQtWidget;
class prmInputDataQtWidget;

class CISST_EXPORT mtsDATAQSerialQtWidget: public QTabWidget, public mtsComponent
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:

    mtsDATAQSerialQtWidget(const std::string & componentName,
			   double periodInSeconds = 50.0 * cmn_ms);
    ~mtsDATAQSerialQtWidget(){}

    void Configure(const std::string & filename = "");
    void Startup(void);
    void Cleanup(void);


protected:
    virtual void timerEvent(QTimerEvent * event);
    virtual void closeEvent(QCloseEvent * event);

    void setupUi(void);
    int TimerPeriodInMilliseconds;

    struct {
      mtsFunctionRead GetInputs;
      prmInputData Inputs;
    } DAQ;
    prmInputDataQtWidget * QPInputData;

    // timing
    mtsIntervalStatistics IntervalStatistics;
    mtsIntervalStatisticsQtWidget * QMIntervalStatistics;
    mtsFunctionRead GetPeriodStatistics;
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsDATAQSerialQtWidget);

#endif // _mtsDATAQSerialQtWidget_h
