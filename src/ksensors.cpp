/*
 * Copyright (C) 2003 noname <s@s.org>
 */

#include "ksensors.h"

#include <qlabel.h>
#include <qapplication.h>

#include <kmainwindow.h>
#include <klocalizedstring.h>
#include <kaboutdata.h>


ksensors::ksensors()
    : KMainWindow(), KXMLGUIClient()
{
    const KAboutData kadAboutData = KAboutData::applicationData();
    
    setCaption ( kadAboutData.displayName() );
    
    // set the shell's ui resource file
    setXMLFile("ksensors5ui.rc");

    new QLabel( "Hello World", this /* , "hello label" */ );
}

ksensors::~ksensors()
{
}

//#include "ksensors.moc"
