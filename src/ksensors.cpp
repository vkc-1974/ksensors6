/*
 * Copyright (C) 2003 noname <s@s.org>
 */

#include <qlabel.h>
#include <qapplication.h>

#include <kmainwindow.h>
#include <klocalizedstring.h>
#include <kaboutdata.h>

#include "general.h"
#include "ksensors.h"


ksensors::ksensors()
    : KMainWindow(), KXMLGUIClient()
{    
    const KAboutData kadAboutData = KAboutData::applicationData();

    setCaption ( kadAboutData.displayName() );

    // set the shell's ui resource file
    setXMLFile( qsFL1( "ksensors5ui.rc") );

    new QLabel( qsFL1( "Hello World" ), this /* , "hello label" */ );
}

ksensors::~ksensors()
{
}

//#include "ksensors.moc"
