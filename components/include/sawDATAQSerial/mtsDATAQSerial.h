// SPDX-License-Identifier: MIT OR LicenseRef-CISST
// Copyright (c) 2016-2019 Johns Hopkins University

// Authors: Jennifer Wu, Anton Deguet
// Created on: 2016

#ifndef _mtsDATAQSerial_h
#define _mtsDATAQSerial_h
#include <stdio.h>
#include <stdlib.h>
#include <cisstOSAbstraction/osaSerialPort.h>
#include <cisstMultiTask/mtsTaskContinuous.h>
#include <cisstParameterTypes/prmInputData.h>
#include <sawDATAQSerial/sawDATAQSerialRevision.h>

// Always include last
#include <sawDATAQSerial/sawDATAQSerialExport.h>

class CISST_EXPORT mtsDATAQSerial: public mtsTaskContinuous {

    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

 public:
    mtsDATAQSerial(const std::string & name, const unsigned int portNumber);
    mtsDATAQSerial(const std::string & name, const std::string & portName);
    ~mtsDATAQSerial(void) {};
    void Configure(const std::string & filename = "");
    void Startup(void);
    void Run(void);
    void Cleanup(void);

 protected:
    void Init(void); // Initialization (called from constructors)
    void StartScanning(void);
    void StopScanning(void);
    void ReadBinary(void);
    void ReadAscii(void);
    //customized function so that when we read, we clear the serial port
    std::string WriteAndCheck(const std::string &);

    // device info
    osaSerialPort mSerialPort;
    std::string mModel;
    std::string mSerialNumber;
    int mFirmware;

    int temp;

    // parsing
    bool mConfigured; //true if the configuration of the device is okay
    bool mConnected; //true if the device is connected
    bool mIsScanning; //true if we are currently scanning
    bool mReadBinary; //true then read as binary false read as floats (change and put in contstructor)
    int mBufferIndex; //where we currently are in the database
    char mBuffer[512]; //used to keep track of the buffer

    // data
    mtsStateTable mDataStateTable;
    prmInputData mInputs;
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsDATAQSerial);

#endif // _mtsDATAQSerial_h
