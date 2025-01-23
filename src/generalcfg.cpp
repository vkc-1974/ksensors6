/***************************************************************************                          
    file:           generalcfg.cpp
    description:    general configuration
    begin:          09/06/2024
    Copyright:      Giuseppe Della Bianca<giusdbg@gmail.com>
 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#include "generalcfg.h"

#include <qgroupbox.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qcheckbox.h>

#include "lmsensorswidget.h"
#include "ksensorsmain.h"
#include "klocalizedstring.h"

GeneralCfg::GeneralCfg( ksensorsMain *kmMainIn, QWidget *parent, const char *name) : GeneralCfgDesign(parent,name)
{
    kmMain = kmMainIn;

    palPanelCfg= new PaletteCfg( boxGeneralPalette );

 boxGeneralPalette->setAlignment( Qt::Vertical );
// boxGeneralPalette->layout()->setSpacing( 6 );
// boxGeneralPalette->layout()->setMargin( 12 );
/* QGridLayout *boxGeneralPaletteLayout = new QGridLayout( this );
 boxGeneralPaletteLayout->setAlignment( Qt::AlignTop );
 boxGeneralPaletteLayout->addWidget( palPanelCfg, 0, 0 ); */

  readGeneralInfo();

 //connect( buttonApply ,SIGNAL(clicked()),this, SLOT(slotApplyChanges()));
  
    connect( qtwMain, SIGNAL( currentChanged( int ) ), this, SLOT( slotMainTabPageChanged( int ) ));  
}

GeneralCfg::~GeneralCfg(){
}

void GeneralCfg::applyGeneralChanges()
{  
    QString panelSizeText;
  
  palPanelCfg->savePalette();
   
    panelSizeText = qcbPanelSize->currentText();  
    panelSizeText.replace ( QRegularExpression( " x .*" ), "");
    if ( panelSizeText.toInt() <= 0 )
        panelSizeText = "64";
    
    setGroupConf ( "ShowWidget" );  
    setEntryConf ( "PanelsSize", panelSizeText.toInt() );
    setEntryConf ( "panelSolid", qcbPanelSolid->isChecked() );
    setEntryConf ( "panelOpacityValue", qdsbPanelOpacityValue->value() );
    setEntryConf ( "windowsSolid", qcbWindowsSolid->isChecked() );
    setEntryConf ( "windowsOpacityValue", qdsbWindowsOpacityValue->value() );
  
    setGroupConf ( "General" );
    setEntryConf ( "AutoStart", CheckBoxAutoStart->isChecked() );
}

void GeneralCfg::applyPreferencesChanges()
{    
    setGroupConf ( "General" );
    setEntryConf ( "UpdateInterval", qdsbUpdTime->value(), 0, ksensorsSetting::DeleteDefault );
}

void GeneralCfg::readGeneralInfo()
{
    int panelSize; 
    QString panelSizeText;

    palPanelCfg->readPalette( "", "", "" );

    setGroupConf ( "ShowWidget" );
    panelSize = getEntryConf ( "PanelsSize", -1, ksensorsSetting::AutoDefault );

    panelSizeText = "";
    panelSizeText.append ( QString::number( panelSize ) ).append ( " x " ).append ( QString::number ( panelSize ) );
     
    qcbPanelSize->setCurrentText( tr2i18n ( panelSizeText.toLatin1() ) );

    bool panelSolid = getEntryConf ( "panelSolid", false, ksensorsSetting::AutoDefault );
    qcbPanelSolid->setChecked( panelSolid );

    double panelOpacityValue = getEntryConf ( "panelOpacityValue", -1.0, ksensorsSetting::AutoDefault );
    qdsbPanelOpacityValue->setValue( panelOpacityValue );

    bool windowsSolid = getEntryConf ( "windowsSolid", false, ksensorsSetting::AutoDefault );
    qcbWindowsSolid->setChecked( windowsSolid );

    double windowsOpacityValue = getEntryConf ( "windowsOpacityValue", -1.0, ksensorsSetting::AutoDefault );
    qdsbWindowsOpacityValue->setValue( windowsOpacityValue );


    setGroupConf ( "General" );
    CheckBoxAutoStart->setChecked( getEntryConf ( "AutoStart", false, ksensorsSetting::AutoDefault ) );
    qdsbUpdTime->setValue ( getSettingUpdateInterval ( "UpdateInterval", -1.0, true ) );    
}

void GeneralCfg::readPreferencesInfo()
{
    setGroupConf ( "General" );
    qdsbUpdTime->setValue ( getSettingUpdateInterval ( "UpdateInterval", -1.0, true ) );
}

void GeneralCfg::slotMainTabPageChanged( int index )
{
    Q_UNUSED( index );
  
    switch ( qtwMain->currentIndex() )
    {
    case 0: 
        readGeneralInfo();  
        
        break;
    case 1: 
        readPreferencesInfo();                       
    
        break;
    }
}

void GeneralCfg::slotApplyChanges()
{
    if (!isVisible())
        return;

    switch ( qtwMain->currentIndex() )
    {
    case 0: 
        applyGeneralChanges();      
        
        break;
    case 1:       
        applyPreferencesChanges(); 
      
      break;
    }
    
    kmMain->updateSensorsPanelsDocks ( "General" );
}

void GeneralCfg::showEvent ( QShowEvent *event )
{
  Q_UNUSED(event);
  
  readGeneralInfo();
}
