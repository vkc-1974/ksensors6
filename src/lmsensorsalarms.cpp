/***************************************************************************
                          lmsensorsalarms.cpp  -  description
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


#include <stdlib.h>

#include <qstring.h>
#include <qapplication.h>
#include <qstandardpaths.h>
#include <qdebug.h>

#include <kprocess.h>
#include <kaboutdata.h>

#include "lmsensorsalarms.h"

Phonon::MediaObject *LMSensorsAlarms::media = 0;

LMSensorsAlarms::LMSensorsAlarms(sensorDevsGroups *sensors, QObject *parent, const char *name)
                                : QObject(/* parent,name */)
{
   Q_UNUSED(parent);
   Q_UNUSED(name);
   
   idTimer = 0;
 sensorCount= 0;
 soundPlay  = "";
 connect( sensors, SIGNAL(valueChanged(Sensor *)) , this, SLOT(setValueChanged(Sensor *)) );
 
   media = new Phonon::MediaObject( this );   
   Phonon::createPath( media, new Phonon::AudioOutput( Phonon::MusicCategory, this ));
}

LMSensorsAlarms::~LMSensorsAlarms()
{
}

//###########################################################################################


void LMSensorsAlarms::runSensorCommand( const QString &name, const QString &value, const QString &cmd)
{
  setenv("SENSOR_NAME" , name.toLatin1(), 1);
  setenv("SENSOR_VALUE", value.toLatin1(), 1);
  runCommand( cmd );
}

void LMSensorsAlarms::runCommand ( const QString &str )
{
   KProcess p;

   p << str;
   p.startDetached(/* KShellProcess::DontCare */);
}

void LMSensorsAlarms::playSound( const QString &sound )
{
   const KAboutData kadAboutData = KAboutData::applicationData();
   
   QString qsSoundFile = QStandardPaths::locate( QStandardPaths::GenericDataLocation, kadAboutData.componentName() + "/sounds/" + sound );
   
//   qDebug() << "\033[91m" << "qDebug(): LMSensorsAlarms::playSound " << sound << qsSoundFile <<"\033[0m";
   
    media->setCurrentSource( QUrl::fromLocalFile ( qsSoundFile ) );
    media->play();
}

//###########################################################################################

void LMSensorsAlarms::setValueChanged(Sensor *sensor)
{
//  setGroupConf ( sensor->objectName() );
    setSensorDevGroupConf ( sensor->getShortName(), sensor->getLongName(), sensor->getSubName() );
   
 if(sensor->getAlarm()) {
    if(!sensor->getAlarmPrevious()) 
    {       
       switch ( getEntryConf ( "Alarm", -1, ksensorsSetting::AutoDefault ) )
       {
        case acSound:

           sensorCount++;
           soundPlay= getEntryConf  ("AlarmSound", QString(), ksensorsSetting::AutoDefault );
           if(sensorCount==1) 
           {
              if ( !idTimer )
                  idTimer = startTimer(3000);
           }
           
           break;

        case acCommand:

           runSensorCommand(
                              sensor->getDescription(),
                              QString::number(sensor->getValue()),
                              getEntryConf  ("AlarmCommand", QString(), ksensorsSetting::AutoDefault )
                            );
           break;
       }
    }
 } else {
    if(sensor->getAlarmPrevious()) {
       if( getEntryConf ( "Alarm", -1, ksensorsSetting::AutoDefault ) ==acSound ) {
          if(--sensorCount==0)  
          {
             if ( idTimer )
             {
               killTimer( idTimer );
               idTimer = 0;
             }
          }
       }
    }
 }
}

void LMSensorsAlarms::timerEvent( QTimerEvent * )
{
    media->setCurrentSource( QUrl::fromLocalFile (soundPlay) );
    media->play();
}
