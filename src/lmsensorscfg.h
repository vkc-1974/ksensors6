/***************************************************************************
                          lmsensorscfg.h  -  description
                             -------------------
    begin                : Mon Aug 13 2001
    Copyright	Giuseppe Della Bianca<giusdbg@gmail.com>

    original author	 : Miguel Novas
    email                : michaell@teleline.es
 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#ifndef LMSENSORSCFG_H
#define LMSENSORSCFG_H

//#include <qobject.h>

#include <kpagedialog.h>

#include "ksensorsmain.h"
#include "ksensorssetting.h"

#include "sensorslist.h"
#include "lmsensorscfgdesign.h"
#include "palettecfg.h"

/**
  *@author 
  */

class LMSensorsCfg : public LMSensorsCfgDesign, public ksensorsSetting
{
Q_OBJECT
public:
	LMSensorsCfg( KPageDialog *kpdKSensorsCfgIn, ksensorsMain *kmMainIn, SensorsList *sensorsListIn, const QString &name = QString() );
	~LMSensorsCfg();

protected Q_SLOTS:

  void slotAccept();

  void slotTestAlarm();
  void slotCurrentSensorChanged(int index);

  void slotMainTabPageChanged(int index);
  void slotComboMinMaxSelected(int index);

public Q_SLOTS:
  void slotApplyChanges();

protected:

  void applySensorChanges();
  void applyPreferencesChanges();
  void applySensorAlarmConfig(Sensor *sensor);

  void readSensorInfo(int currentRow);
  void readPreferencesInfo();
  void readSensorsList();
  
protected:
  virtual void showEvent ( QShowEvent *event ) override;

private:

  PaletteCfg *palPanelCfg;

    bool disabSetHeader;

    KPageDialog *kpdKSensorsCfg;
    ksensorsMain *kmMain;
    SensorsList *sensorsList;

  Sensor      *curSensor;
};

#endif
