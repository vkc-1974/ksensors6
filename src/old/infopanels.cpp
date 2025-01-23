/***************************************************************************
                          infopanels.cpp  -  description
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

#include "infopanels.h"



InfoPanels::InfoPanels(QWidget *panelsWidget, QObject *parent, const char *name) /* : PanelsGroup(panelsWidget,parent,name) */
{
   Q_UNUSED(parent);
   Q_UNUSED(name);
   
 widget= panelsWidget;
 timerPanelCount=0;
 timer = new QTimer(this);
/* configChanged("proc.CPUINFO");
 configChanged("proc.RAMINFO");
 configChanged("proc.SWAPINFO");
 configChanged("proc.CPULOAD");
 configChanged("proc.UPTIME"); */
}

InfoPanels::~InfoPanels(){
}

void InfoPanels::configChanged( const QString &name )
{
  if(!strcmp(name.toLatin1(), "proc")) readUpdateInterval();
  else 
  {
     setGroupConf ( name );
     
     Panel *panel= widget->findChild<Panel *>(name);
     if ( getEntryConf ( "show", false, ksensorsSetting::AutoDefault ) != (bool)panel )
     {
       if(panel) delete panel;
       else {
/*          if(!strcmp(name.toLatin1(),"proc.CPUINFO" )) panel= new CpuPanel(widget,name);
          else
          if(!strcmp(name.toLatin1(),"proc.RAMINFO" )) panel= new RamPanel(widget,name,RamPanel::memRAM);
          else
          if(!strcmp(name.toLatin1(),"proc.SWAPINFO")) panel= new RamPanel(widget,name,RamPanel::memSWAP);
          else
          if(!strcmp(name.toLatin1(),"proc.CPULOAD" )) panel= new CpuTimePanel(widget,name);
          else
          if(!strcmp(name.toLatin1(),"proc.UPTIME"  )) panel= new UpTimePanel(widget,name); */
          if(panel) timerConnect(panel);
       }
     }
  }
}

void InfoPanels::timerConnect(Panel *display)
{
 if(timerPanelCount==0) timer->start( cfgReadUpdateInterval()*1000 );
 connect( timer  , SIGNAL(timeout()  ), display, SLOT(updateInfo()) );
 connect( display, SIGNAL(destroyed()), this   , SLOT(infoPanelDestroyed()) );
 timerPanelCount++;
}

void InfoPanels::infoPanelDestroyed()
{
 if(--timerPanelCount<=0) timer->stop();
}

void InfoPanels::cfgWriteUpdateInterval(int interval)
{
???? this is wrong ????
    setGroupConf ( "ShowWidget" );
    setEntryConf ( "UpdateInterval", interval, 0, ksensorsSetting::DeleteDefault );
}

int InfoPanels::cfgReadUpdateInterval()
{
???? this is wrong ????
    setGroupConf ( "ShowWidget" );

    return getEntryConf ( getUpdateInterval ( "ShowWidget", false ) );
}

void InfoPanels::readUpdateInterval()
{
 timer->setInterval(cfgReadUpdateInterval()*1000);
}

// ******************* Public static methods **********************

