/***************************************************************************
                          ksensorssplash.h  -  description
                             -------------------
    begin                : 09/06/2024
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

#ifndef KSENSORSSPLASH_H
#define KSENSORSSPLASH_H

#include <qwidget.h>
//#include <qwidget.h>


/**
  *@original author Miguel Novas
  */

class KSensorsSplash : public QWidget  {
 Q_OBJECT
public:

  KSensorsSplash(QWidget *parent = nullptr, const QString &name = QString() );
	~KSensorsSplash();

protected:

  int idTimer;
  
  void timerEvent( QTimerEvent * ) override;
};

#endif
