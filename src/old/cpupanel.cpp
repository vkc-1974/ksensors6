/***************************************************************************
                          cpudisplay.cpp  -  description
                             -------------------
    begin                : Sun Nov 25 2001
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

#include "cpupanel.h"
#include "qlcddraw.h"
#include "procinfo.h"

#include <qcolor.h>
#include <qpainter.h>
#include <qlcdnumber.h>
#include <qdebug.h>

#include <string.h>

CpuPanel::CpuPanel(QWidget *parent, const QString &name ) : Panel( /* parent */ 0,name)
{
 sCpu= "Unknown";
 getCpuInfoValue("model name",sCpu);
 adjustString(sCpu,16);

 sVendor= "Unknown";
 getCpuInfoValue("vendor_id",sVendor);
 adjustString(sVendor,16);

 sBogomips= "0";
 getCpuInfoValue("bogomips",sBogomips);
 sBogomips = qsFL1( "%1 BMPS" ).arg( sBogomips.toDouble(), 0, 'f', 0, QChar::fromLatin1 ( ' ' ) );
 
 QString sSpeed= "0";
 getCpuInfoValue("cpu MHz",sSpeed);
 sSpeed = qsFL1( "%1" ).arg( sSpeed.toDouble(), 0, 'f', 0, QChar::fromLatin1 ( ' ' ));
 
 speed= new QLCDNumber(this);
 speed->setGeometry(6,20,52,26);
 speed->setDigitCount(sSpeed.length());
 speed->setSegmentStyle(QLCDNumber::Filled);
 speed->setFrameShape(QFrame::NoFrame);
 speed->display(sSpeed);
 QPalette cg= speed->palette();
 cg.setColor( QPalette::WindowText, QColor( 255, 0, 0) );
 cg.setColor( QPalette::Light, QColor( 255, 0, 0) );
 cg.setColor( QPalette::Midlight, QColor( 231, 232, 246) );
 cg.setColor( QPalette::Dark, QColor( 104, 105, 118) );
 cg.setColor( QPalette::Mid, QColor( 139, 140, 158) );
 cg.setColor( QPalette::Window, palette().color ( QPalette::Active, QPalette::Window ));

 speed->setPalette(cg);
 speed->installEventFilter(this);
 
 setParent( parent );
 show();
}

CpuPanel::~CpuPanel()
{
}

void CpuPanel::updateInfo()
{
 getCpuInfoValue("bogomips",sBogomips);
 sBogomips = qsFL1( "%1 BMPS" ).arg ( sBogomips.toDouble(), 0, 'f', 0, QChar::fromLatin1 ( ' ' ) );

 getCpuInfoValue("cpu MHz",sSpeed);
 sSpeed = qsFL1( "%1" ).arg( sSpeed.toDouble(), 0, 'f', 0, QChar::fromLatin1 ( ' ' ));
 
 speed->setDigitCount(sSpeed.length());
 speed->display(sSpeed);
 update();
}

void CpuPanel::drawContents(QPainter *p)
{
 int w= width();
 int h= height();

 int i2= (h * 4) / 5;
 int th= h-i2-h/11;

 QLcd::draw(p, 2,h/10,w-4,th,sCpu.toLatin1(),QLcd::alignJustify, &getColorTitle());
 QLcd::draw(p, 2,i2+1,w-4,th,sBogomips.toLatin1(),QLcd::alignCenter,&getColorTitle());
}

void CpuPanel::paletteChange( const QPalette &oldPalette)
{
   Q_UNUSED(oldPalette);
   
QPalette cg= speed->palette();

 cg.setColor( QPalette::Window, palette().color ( QPalette::Active, QPalette::Window ) );
 
 speed->setPalette(cg);
}


void CpuPanel::resizeEvent ( QResizeEvent *e )
{
   Q_UNUSED(e);

 int w= width();
 int h= height();

 int mw= w/10;

 speed->setGeometry(mw,h/3,w-mw*2,(h*2)/5);
}

void CpuPanel::paintEvent( QPaintEvent *e )
{
   Panel::paintEvent( e );
   
   QPainter p(this);
   drawContents(&p);
}
