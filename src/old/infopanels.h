/***************************************************************************
                          infopanels.h  -  description
                             -------------------
    begin                : vie may 10 2002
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

#ifndef INFOPANELS_H
#define INFOPANELS_H

#include <qtimer.h>

#include "ksensorssetting.h"

// #include "panelsgroup.h"
#include "cpupanel.h"
#include "rampanel.h"
#include "cputimepanel.h"
#include "uptimepanel.h"

/**
  *@original author Miguel Novas
  */

class InfoPanels : public QObject /*, public PanelsGroup  */, public ksensorsSetting
{
Q_OBJECT

public:
  InfoPanels(QWidget *panelsWidget, QObject *parent=0, const char *name=0);
	~InfoPanels();

   int  cfgReadUpdateInterval();
   void cfgWriteUpdateInterval(int interval);

public Q_SLOTS:

   void configChanged( const QString &name );

protected Q_SLOTS:

   void infoPanelDestroyed();

private:

   int        timerPanelCount;
   QTimer    *timer;
   QWidget   *widget;

   void readUpdateInterval();
   void timerConnect(Panel *display);
};

#endif
