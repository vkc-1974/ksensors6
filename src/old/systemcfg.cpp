/***************************************************************************
                          systemcfg.cpp  -  description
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

#include <qspinbox.h>
#include <qpushbutton.h>
#include <qgroupbox.h>
#include <qcheckbox.h>
#include <qlayout.h>
#include <qtabwidget.h>
#include <klocalizedstring.h>
#include "systemcfg.h"

#include "lmsensorswidget.h"


SystemCfg::SystemCfg(sensorDevsGroups *lsensors, QWidget *parent, const QString &name ): SystemCfgDesign(parent,name)
{
 sensors= lsensors;

 palPanelCfg= new PaletteCfg( boxPanelPalette );
// boxPanelPalette->layout()->setSpacing( 6 );
// boxPanelPalette->layout()->setMargin( 12 );
/* QGridLayout *boxPanelPaletteLayout = new QGridLayout( boxPanelPalette );
 boxPanelPaletteLayout->setAlignment( Qt::AlignTop );
 boxPanelPaletteLayout->addWidget( palPanelCfg, 0, 0 ); */

 connect( TabWidget  ,SIGNAL(currentChanged(int)), this, SLOT(slotTabWidgetChanged(int)));
 //connect( buttonApply ,SIGNAL(clicked()),this, SLOT(slotApplyChanges()));

 connect( listSensors,SIGNAL(currentRowChanged(int)),this,SLOT(slotCurrentSensorChanged(int)) );
 
 listSensors->clear();
 listSensors->addItem( i18n("CPU Info"));
 listSensors->addItem( i18n("CPU Load"));
 listSensors->addItem( i18n("RAM Used"));
 listSensors->addItem( i18n("SWAP Used"));
 listSensors->addItem( i18n("Up Time"));
 listSensors->setCurrentRow( 0 );
 readSensorInfo(0);

}

SystemCfg::~SystemCfg(){
}

void SystemCfg::slotTabWidgetChanged(int index)
{
  Q_UNUSED(index)
  
  switch(TabWidget->currentIndex())
  {
  case 0: 
  case 1:      
    readSensorInfo(listSensors->currentRow());
      
      break;
    case 2: readPreferencesInfo();                       break;
  }
}

const char *SystemCfg::getPanelName(int index)
{
 switch(index) {
   case 0:  return "proc.CPUINFO";
   case 1:  return "proc.CPULOAD";
   case 2:  return "proc.RAMINFO";
   case 3:  return "proc.SWAPINFO";
   case 4:  return "proc.UPTIME";
 }
 return 0;
}

void SystemCfg::slotCurrentSensorChanged(int currentRow)
{
 readSensorInfo(currentRow);
}

void SystemCfg::readSensorInfo(int index)
{
    const char *panelName= getPanelName(index);
    
//  setGroupConf ( panelName );
    setSensorDevGroupConf ( getShortName(), getLongName(), getSubName() );
    checkShow->setChecked ( getEntryConf ( "show", false, ksensorsSetting::AutoDefault ) );
    qcbShowInDock->setChecked ( getEntryConf ( "showInDock", false, ksensorsSetting::AutoDefault ) );
 
 palPanelCfg->readPalette(panelName);
}

void SystemCfg::readPreferencesInfo()
{
    SpinUpdateTime->setValue( getUpdateInterval ( "ShowWidget", false ) );
}


void SystemCfg::writeSensorInfo(int index)
{
    const char *panelName= getPanelName(index);

//  setGroupConf ( panelName );
    setSensorDevGroupConf ( getShortName(), getLongName(), getSubName() );
    setEntryConf ( "show", checkShow->isChecked() );
    setEntryConf ( "showInDock", qcbShowInDock->isChecked() );    

 palPanelCfg->savePalette();
 sensors->emitConfigChanged(panelName);
}

void SystemCfg::writePreferencesInfo()
{
???? this is wrong ????  
    setGroupConf ("ShowWidget");
    setEntryConf ( "UpdateInterval", SpinUpdateTime->value(), 0, ksensorsSetting::DeleteDefault );

 sensors->emitConfigChanged("proc");
}

void SystemCfg::slotApplyChanges()
{
  if (!isVisible())
	  return;
  switch(TabWidget->currentIndex())
  {
  case 0:
  case 1:    
    writeSensorInfo(listSensors->currentRow()); 
      
      break;
    case 2: writePreferencesInfo();          break;
  }
}

void SystemCfg::showEvent ( QShowEvent *event )
{
  Q_UNUSED(event);
  
  int index = TabWidget->currentIndex();
  
  if ( index >= 0 )
    slotTabWidgetChanged ( index );
}
