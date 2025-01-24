/***************************************************************************
                          systemcfg.h  -  description
                             -------------------
    begin                : vie may 17 2002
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

#ifndef SYSTEMCFG_H
#define SYSTEMCFG_H

#include "ksensorssetting.h"

#include "systemcfgdesign.h"

#include <lmsensors.h>
#include <palettecfg.h>

/**
  *@original author Miguel Novas
  */

class SystemCfg : public SystemCfgDesign, public ksensorsSetting
{
Q_OBJECT
public:
	SystemCfg(sensorDevsGroups *lsensors, QWidget *parent = nullptr, const QString &name = QString() );
	~SystemCfg();

protected Q_SLOTS:
  void slotCurrentSensorChanged(int currentRow);
  void slotTabWidgetChanged(int index);

  void readSensorInfo(int index);
  void readPreferencesInfo();
  void writeSensorInfo(int index);
  void writePreferencesInfo();

public Q_SLOTS:
  void slotApplyChanges();

protected:
  virtual void showEvent ( QShowEvent *event ) override;
  
private:

//  int indexCurSensor;
  sensorDevsGroups *sensors;
  PaletteCfg *palPanelCfg;
  const char *getPanelName(int index);
};

#endif
