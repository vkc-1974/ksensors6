/***************************************************************************
                          lmsensorsalarms.h  -  description
                             -------------------
    begin                : Wed Nov 14 2001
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

#ifndef LMSENSORSALARMS_H
#define LMSENSORSALARMS_H

#include <qobject.h>
#include <qstring.h>

#include <phonon/audiooutput.h>
#include <phonon/mediaobject.h>

#include "ksensorssetting.h"

#include "sensordevsgroups.h"

/**
  *@original author Miguel Novas
  */

class LMSensorsAlarms : public QObject, public ksensorsSetting
{
Q_OBJECT
public:
	LMSensorsAlarms(sensorDevsGroups *sensors, QObject *parent=0, const char *name=0);
	~LMSensorsAlarms();

  static void    runSensorCommand( const QString &name, const QString &value, const QString &cmd );
  static void    playSound( const QString &sound );
public slots:

  void setValueChanged(Sensor *);

private:

  int     sensorCount;
  QString soundPlay;
  static Phonon::MediaObject *media;
  int idTimer;

  static void runCommand( const QString &str );

  void timerEvent( QTimerEvent * ) override;
};

#endif
