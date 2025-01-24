/***************************************************************************
                          cpudisplay.h  -  description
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

#ifndef CPUPANEL_H
#define CPUPANEL_H

#include "panel.h"

#include <qlcdnumber.h>
#include "qlcdstring.h"

/**
  *@original author Miguel Novas
  */

#include <stdio.h>

class CpuPanel : public Panel  {
Q_OBJECT
public:
	CpuPanel(QWidget *parent = nullptr, const QString &name = QString() );
	~CpuPanel();

protected:

  void drawContents ( QPainter *p );
  void paletteChange( const QPalette &oldPalette);
  
  void paintEvent( QPaintEvent *e ) override;

private:

  void updateInfo() override;

  QLCDNumber *speed;

  QString sCpu,sVendor,sSpeed,sBogomips;

  void resizeEvent ( QResizeEvent *e ) override;
};

#endif
