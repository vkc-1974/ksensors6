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

#ifndef UPTIMEPANEL_H
#define UPTIMEPANEL_H

#include "panel.h"
#include "qlcdstring.h"

#include <qstring.h>

/**
  *@original author Miguel Novas
  */

class UpTimePanel : public Panel  {
Q_OBJECT
public:
	UpTimePanel(QWidget *parent=0, const QString &name = "");
	~UpTimePanel();

protected:

  void updateInfo() override;
  void drawContents ( QPainter *p );
  
  void paintEvent( QPaintEvent *e ) override;

private:

  QLCDString *lcd;
  void resizeEvent ( QResizeEvent *e ) override;
};

#endif
