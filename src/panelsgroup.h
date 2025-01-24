/***************************************************************************
                          panelsfactory.h  -  description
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

#ifndef PANELSGROUP_H
#define PANELSGROUP_H

#include <qobject.h>

#include <panel.h>
/**
  *@original author Miguel Novas
  */

class PanelsGroup : public QObject  {
Q_OBJECT
public:

 PanelsGroup(QWidget *widget, QObject *parent = nullptr, const QString &name = QString() ) { Q_UNUSED(widget); Q_UNUSED(parent); Q_UNUSED(name); };
 	~PanelsGroup() {};


public Q_SLOTS:

};

#endif
