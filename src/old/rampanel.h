/***************************************************************************
                          rampanel.h  -  description
                             -------------------
    begin                : Fri Jan 11 2002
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

#ifndef RAMPANEL_H
#define RAMPANEL_H

#include <panel.h>
#include <qdialarc.h>
#include <qlcdstring.h>

/**
  *@original author Miguel Novas
  */

class RamPanel : public Panel  {
public:

  enum RamType { memRAM, memSWAP };

	RamPanel(QWidget *parent = 0, const QString &name = "", RamType type= memRAM);
	~RamPanel();

protected:

  RamType ramType;
  int memTotal,memUsed;
  QDialArc *arc;
  QLCDString *lcd1,*lcd2;
  void updateInfo() override;
  void paletteChange(const QPalette &oldPalette);
  void resizeEvent ( QResizeEvent *e ) override;
};

#endif
