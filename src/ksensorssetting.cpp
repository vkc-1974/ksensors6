/***************************************************************************
    file:           ksensorssetting.h
    description:    settings management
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

#include "ksensorssetting.h"

#include <kconfig.h>

bool ksensorsSetting::isAutoStartOpt = false;
bool ksensorsSetting::noDockOpt = false;
bool ksensorsSetting::showSplashOpt = false;

/***************************************************************************
    constructor
 ***************************************************************************/

ksensorsSetting::ksensorsSetting()
{
    kscpConfig = KSharedConfig::openConfig();
}

/***************************************************************************
    destructor
 ***************************************************************************/

ksensorsSetting::~ksensorsSetting()
{

}

/***************************************************************************
    get palette
 ***************************************************************************/

void ksensorsSetting::getDefaultPalette (QPalette &pal)
{
    pal.setColor ( QPalette::Base, Qt::white );
    pal.setColor ( QPalette::Background, Qt::white );
    pal.setColor ( QPalette::Light, Qt::white );
    pal.setColor ( QPalette::Dark, Qt::black );
    pal.setColor ( QPalette::Foreground, Qt::black );
    pal.setColor ( QPalette::Text, Qt::black ); 
}

bool ksensorsSetting::getPalette ( QPalette &pal, const QString &name, bool returnDefault )
{
    setGroupConf ( !name.isEmpty() ? name : "General" );

    if ( getEntryConf ( "PaletteActive", false, ksensorsSetting::AutoDefault ))
    {
        pal.setColor ( QPalette::Base, getEntryConf ("ColorBackground", QColor(), ksensorsSetting::AutoDefault) );
        pal.setColor ( QPalette::Background, getEntryConf ("ColorBackground", QColor(), ksensorsSetting::AutoDefault) );
        pal.setColor ( QPalette::Light, getEntryConf ("ColorBackground", QColor(), ksensorsSetting::AutoDefault) );
        pal.setColor ( QPalette::Dark, getEntryConf ("ColorShadow", QColor(), ksensorsSetting::AutoDefault) );
        pal.setColor ( QPalette::Foreground, getEntryConf ("ColorValue", QColor(), ksensorsSetting::AutoDefault) );
        pal.setColor ( QPalette::Text, getEntryConf ("ColorTitle", QColor(), ksensorsSetting::AutoDefault) );

        return true;
    }
    else
    {
        if (returnDefault)
        {
            getDefaultPalette( pal );

            return true;
        }
    }

    return false;
}

/***************************************************************************
    get update interval
 ***************************************************************************/

double ksensorsSetting::getSettingUpdateInterval ( const QString &key, double dMinimum, bool returnDefault )
{
    double dCheckDefault, value;
    KConfigGroup kcgConfigGen;

    dCheckDefault = -1.0;

    value = getEntryConf ( key, dCheckDefault, ksensorsSetting::Default );

    if ( returnDefault )
    {        
        if ( kcgConfig.name() != "General" && ( qFuzzyIsNull ( ( value - dCheckDefault ) ) || qFuzzyIsNull ( value ) ) )
        {
            kcgConfigGen = kscpConfig->group ( "General" );
            value = kcgConfigGen.readEntry ( key, dCheckDefault );
        }

        if ( qFuzzyIsNull ( ( value - dCheckDefault ) ) || qFuzzyIsNull ( value ) )
            value = 5.0;
    }

    if ( qFuzzyIsNull ( ( value - dCheckDefault ) ) )
        value = 0.0;
    
    if ( ( value - dMinimum  ) < -std::numeric_limits<double>::epsilon() )
        value = dMinimum;

    return value;
}

/***************************************************************************
    set config group of sensor device
 ***************************************************************************/

void ksensorsSetting::setSensorDevGroupConf ( const QString &shortName, const QString longName, const QString subName )
{
    bool enabShort, enabLong;
    QString qsDefault, qsConfSubName;
    KConfigGroup kcgConfigShort, kcgConfigShortOld;

    enabShort = true;
    enabLong = !longName.isEmpty();

    if ( enabLong )
    {
        kcgConfig = kscpConfig->group ( longName );

        enabShort = !kcgConfig.exists();
    }

    if ( enabShort && enabLong )
    {
        kcgConfigShort = kscpConfig->group ( shortName );

        if ( kcgConfigShort.exists() )
        {
            kcgConfigShort.copyTo ( &kcgConfig );
            kcgConfigShort.deleteGroup();
        }
    }
    
    kcgConfig = kscpConfig->group ( ( enabLong ? longName : shortName ) );

    if ( kcgConfig.exists() )
    {
        qsConfSubName = kcgConfig.readEntry ( "SubName", qsDefault );

        if ( !qsConfSubName.isEmpty() && !subName.isEmpty() && qsConfSubName != subName )
        {
            kcgConfigShortOld = kscpConfig->group ( longName + "_old" );
            
            kcgConfig.copyTo ( &kcgConfigShortOld );
            kcgConfig.deleteGroup();
        }
    }
}

/***************************************************************************
    set the parameter
 ***************************************************************************/

void ksensorsSetting::setPar ( const QString &name,  const bool value )
{
    if ( name == "isAutoStartOpt" )
        isAutoStartOpt = value;
    else if ( name == "noDockOpt" )
        noDockOpt = value;
    else if ( name == "showSplashOpt" )
        showSplashOpt = value;
}

/***************************************************************************
    get the parameter
 ***************************************************************************/

bool ksensorsSetting::getPar ( const QString &name )
{
    bool value = false;

    if ( name == "isAutoStartOpt" )
        value = isAutoStartOpt;
    else if ( name == "noDockOpt" )
        value = noDockOpt;
    else if ( name == "isAutoStartOpt" )
        value = isAutoStartOpt;

    return value;
}

/***************************************************************************
    set the config group
 ***************************************************************************/

void ksensorsSetting::setGroupConf ( const QString &group )
{
    kcgConfig = kscpConfig->group ( group );
}

/***************************************************************************
    get the config entry value
 ***************************************************************************/

bool ksensorsSetting::getEntryConf ( const QString &key, bool bDefault, Type type )
{
    bool value;
    QStringList qslTrueList, qslFalseList;

    if ( type == Type::AutoDefault )
    {
        qslTrueList << "AutoStart" << "showWidget" << "windowsSolid";
        qslFalseList << "show" << "showInDock" << "panelSolid" << "PaletteActive";

        if ( qslTrueList.indexOf (key) >= 0  )
            bDefault = true;
        else if ( qslFalseList.indexOf (key) >= 0 )
            bDefault = false;
    }

    value =  kcgConfig.readEntry ( key, bDefault );

    if ( kcgConfig.name() == "General" )
    {
        if ( key == "showWidget" )
        {
            if ( noDockOpt )
                value = true;
        }
    }

    return  value;
} // bool getEntryConf ( const QString &key, bool bDefault, Type type )

int ksensorsSetting::getEntryConf ( const QString &key, int iDefault, Type type )
{
    int value;

    if ( type == Type::AutoDefault )
    {
        if ( key == "desktop" )
            iDefault = 0;
        else if ( key == "Alarm" )
            iDefault = Actions::acNothing;
        else if ( key == "PanelsSize" )
            iDefault = 64;
    }

    value = kcgConfig.readEntry ( key, iDefault );

//  if ( kcgConfig.name() == "General" )
    {
        if ( key == "desktop" )
        {
            if ( noDockOpt )
                value = 0;
        }
    }

    return  value;
} // int getEntryConf ( const QString &key, int iDefault, Type type )

double ksensorsSetting::getEntryConf ( const QString &key, double dDefault, Type type )
{
    double value;
    QString qsValue;
    
    if ( type == Type::AutoDefault )
    {
        if ( key == "UpdateInterval" )
            dDefault = 5.0;
        else if ( key == "panelOpacityValue" || key == "windowsOpacityValue" )
            dDefault = 100.0;
    }

    value = kcgConfig.readEntry ( key, dDefault );

//  if ( kcgConfig.name() == "ShowWidget" )
    {
        if ( key == "panelOpacityValue" )
        {
            qsValue = getEntryConf ( "panelSolid", "empty", Type::Default );

            if ( qsValue == "empty" )
            {
                if ( getEntryConf ( "panelSolid", false, Type::AutoDefault ) )
                    qsValue = 100.0;
                else
                    qsValue = 70.0;
            }
        }
        else if ( key == "windowsOpacityValue" )
        {
            qsValue = getEntryConf ( "windowsSolid", "empty", Type::Default );

            if ( qsValue == "empty" )
            {
                if ( getEntryConf ( "windowsSolid", false, Type::AutoDefault ) )
                    qsValue = 100.0;
                else
                    qsValue = 70.0;
            }
        }
    }

    return  value;
} // double getEntryConf ( const QString &key, double dDefault, Type type );

QString ksensorsSetting::getEntryConf ( const QString &key, QString qsDefault, Type type )
{
    if ( type == Type::AutoDefault )
    {
        if ( key == "AlarmSound" )
            qsDefault = "ksensors_alert.wav";
        else if ( key == "Scale" )
            qsDefault = "C";
    }

    return  ( kcgConfig.readEntry ( key, qsDefault ) );
} // QString getEntryConf ( const QString &key, QString qsDefault, Type type )

QColor ksensorsSetting::getEntryConf ( const QString &key, QColor qcDefault, Type type )
{
    if ( type == Type::AutoDefault )
    {
        if ( key == "colorNormal" )
            qcDefault = QColor ( Qt::darkGreen );
        else if ( key == "colorAlarm" )
            qcDefault = QColor ( Qt::red );
        else if ( key == "ColorBackground" )
            qcDefault = QColor ( Qt::white );
        else if ( key == "ColorShadow" || key == "ColorValue" || key == "ColorTitle")
            qcDefault = QColor ( Qt::black );
    }

    return  ( kcgConfig.readEntry ( key, qcDefault ) );
} // QColor getEntryConf ( const QString &key, QColor qcDefault, Type type )


QPoint ksensorsSetting::getEntryConf ( const QString &key, QPoint qpDefault, Type type )
{
    if ( type == Type::AutoDefault )
    {
        if ( key == "showPos" )
            qpDefault = QPoint (-1, -1);
    }

    return  ( kcgConfig.readEntry ( key, qpDefault ) );
} // QPoint getEntryConf ( const QString &key, QPoint qpDefault, Type type )

QRect ksensorsSetting::getEntryConf ( const QString &key, QRect qrDefault, Type type )
{
    if ( type == Type::AutoDefault )
    {
        if ( key == "geometry" )
            qrDefault = QRect ( 32, 32, 64*4, 64*3 );
    }

    return  ( kcgConfig.readEntry ( key, qrDefault ) );
} // QRect getEntryConf ( const QString &key, QRect qrDefault, Type type )

/***************************************************************************
    set the config entry value
 ***************************************************************************/

void ksensorsSetting::setEntryConf ( const QString &key, const bool value )
{
     kcgConfig.writeEntry ( key, value );
}

void ksensorsSetting::setEntryConf ( const QString &key, const int value )
{
    kcgConfig.writeEntry ( key, value );
}

void ksensorsSetting::setEntryConf ( const QString &key, const double value, double dDefault, Type type )
{
    if ( type == Type::DeleteDefault && value == dDefault )
        kcgConfig.deleteEntry ( key );
    else    
        kcgConfig.writeEntry ( key, value );
}

void ksensorsSetting::setEntryConf ( const QString &key, const QString &value )
{
    kcgConfig.writeEntry ( key, value );
}

void ksensorsSetting::setEntryConf ( const QString &key, const QColor &value )
{
    kcgConfig.writeEntry ( key, value );
}

void ksensorsSetting::setEntryConf ( const QString &key, const QPoint &value )
{
    kcgConfig.writeEntry ( key, value );
}

void ksensorsSetting::setEntryConf ( const QString &key, const QRect &value )
{
    kcgConfig.writeEntry ( key, value );
}

/***************************************************************************
    sync the configuration
 ***************************************************************************/

bool ksensorsSetting::syncConf()
{
    return ( kscpConfig->sync() );
}
