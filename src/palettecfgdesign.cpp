#include <klocalizedstring.h>
/****************************************************************************
** Form implementation generated from reading ui file './palettecfgdesign.ui'
**
** Created: mer aoû 18 23:39:05 2004
**      by: The User Interface Compiler ($Id: qt/main.cpp   3.3.3   edited Nov 24 2003 $)
**
** WARNING! All changes made in this file will be lost!
****************************************************************************/

#include "palettecfgdesign.h"

#include <qvariant.h>
#include <qframe.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qcombobox.h>
#include <kcolorbutton.h>
#include <qlayout.h>
#include <qtooltip.h>
#include <qwhatsthis.h>

/*
 *  Constructs a PaletteCfgDesign as a child of 'parent', with the
 *  name 'name' and widget flags set to 'f'.
 */
PaletteCfgDesign::PaletteCfgDesign( QWidget* parent, const char* name, Qt::WindowFlags fl )
    : QWidget( parent /*, name */ , fl )
{
    if ( !name )
	setObjectName( "PaletteCfgDesign" );
    
    parent->setSizePolicy( QSizePolicy::Expanding, QSizePolicy::Expanding );
    
//    setSizePolicy( QSizePolicy( QSizePolicy::Expanding, QSizePolicy::Minimum ) );
    PaletteCfgDesignLayout = new QGridLayout( parent ); 

    framePanel = new QFrame( this );
    framePanel->setMinimumSize( QSize( 64, 64 ) );
    framePanel->setMaximumSize( QSize( 64, 64 ) );
    QPalette pal;

    pal.setColor( QPalette::Active, QPalette::Foreground, Qt::black );
    pal.setColor( QPalette::Active, QPalette::Button, QColor( 228, 228, 228) );
    pal.setColor( QPalette::Active, QPalette::Light, Qt::white );
    pal.setColor( QPalette::Active, QPalette::Midlight, QColor( 241, 241, 241) );
    pal.setColor( QPalette::Active, QPalette::Dark, QColor( 114, 114, 114) );
    pal.setColor( QPalette::Active, QPalette::Mid, QColor( 152, 152, 152) );
    pal.setColor( QPalette::Active, QPalette::Text, Qt::black );
    pal.setColor( QPalette::Active, QPalette::BrightText, Qt::white );
    pal.setColor( QPalette::Active, QPalette::ButtonText, Qt::black );
    pal.setColor( QPalette::Active, QPalette::Base, Qt::white );
    pal.setColor( QPalette::Active, QPalette::Background, Qt::white );
    pal.setColor( QPalette::Active, QPalette::Shadow, Qt::black );
    pal.setColor( QPalette::Active, QPalette::Highlight, QColor( 10, 95, 137) );
    pal.setColor( QPalette::Active, QPalette::HighlightedText, Qt::white );
    pal.setColor( QPalette::Active, QPalette::Link, Qt::black );
    pal.setColor( QPalette::Active, QPalette::LinkVisited, Qt::black );

    pal.setColor( QPalette::Inactive, QPalette::Foreground, Qt::black );
    pal.setColor( QPalette::Inactive, QPalette::Button, QColor( 228, 228, 228) );
    pal.setColor( QPalette::Inactive, QPalette::Light, Qt::white );
    pal.setColor( QPalette::Inactive, QPalette::Midlight, Qt::white );
    pal.setColor( QPalette::Inactive, QPalette::Dark, QColor( 114, 114, 114) );
    pal.setColor( QPalette::Inactive, QPalette::Mid, QColor( 152, 152, 152) );
    pal.setColor( QPalette::Inactive, QPalette::Text, Qt::black );
    pal.setColor( QPalette::Inactive, QPalette::BrightText, Qt::white );
    pal.setColor( QPalette::Inactive, QPalette::ButtonText, Qt::black );
    pal.setColor( QPalette::Inactive, QPalette::Base, Qt::white );
    pal.setColor( QPalette::Inactive, QPalette::Background, Qt::white );
    pal.setColor( QPalette::Inactive, QPalette::Shadow, Qt::black );
    pal.setColor( QPalette::Inactive, QPalette::Highlight, QColor( 10, 95, 137) );
    pal.setColor( QPalette::Inactive, QPalette::HighlightedText, Qt::white );
    pal.setColor( QPalette::Inactive, QPalette::Link, Qt::black );
    pal.setColor( QPalette::Inactive, QPalette::LinkVisited, Qt::black );

    pal.setColor( QPalette::Disabled, QPalette::Foreground, QColor( 128, 128, 128) );
    pal.setColor( QPalette::Disabled, QPalette::Button, QColor( 228, 228, 228) );
    pal.setColor( QPalette::Disabled, QPalette::Light, Qt::white );
    pal.setColor( QPalette::Disabled, QPalette::Midlight, Qt::white );
    pal.setColor( QPalette::Disabled, QPalette::Dark, QColor( 114, 114, 114) );
    pal.setColor( QPalette::Disabled, QPalette::Mid, QColor( 152, 152, 152) );
    pal.setColor( QPalette::Disabled, QPalette::Text, Qt::black );
    pal.setColor( QPalette::Disabled, QPalette::BrightText, Qt::white );
    pal.setColor( QPalette::Disabled, QPalette::ButtonText, QColor( 128, 128, 128) );
    pal.setColor( QPalette::Disabled, QPalette::Base, Qt::white );
    pal.setColor( QPalette::Disabled, QPalette::Background, Qt::white );
    pal.setColor( QPalette::Disabled, QPalette::Shadow, Qt::black );
    pal.setColor( QPalette::Disabled, QPalette::Highlight, QColor( 10, 95, 137) );
    pal.setColor( QPalette::Disabled, QPalette::HighlightedText, Qt::white );
    pal.setColor( QPalette::Disabled, QPalette::Link, Qt::black );
    pal.setColor( QPalette::Disabled, QPalette::LinkVisited, Qt::black );

    framePanel->setPalette( pal );
    framePanel->setFrameShape( QFrame::Panel );
    framePanel->setFrameShadow( QFrame::Raised );
    framePanel->setAutoFillBackground( true );

    labelTitle = new QLabel( framePanel );
    labelTitle->setGeometry( QRect( 8, 40, 50, 20 ) );
    QFont labelTitle_font(  labelTitle->font() );
    labelTitle_font.setPointSize( 7 );
    labelTitle->setFont( labelTitle_font ); 
    labelTitle->setAlignment( Qt::AlignCenter );

    labelValue = new QLabel( framePanel );
    labelValue->setGeometry( QRect( 7, 16, 50, 20 ) );
    labelValue->setAlignment( Qt::AlignCenter );

    PaletteCfgDesignLayout->addWidget( framePanel, 0, 0, 0, 1 );

    buttonDefaultPalette = new QPushButton( this );
    buttonDefaultPalette->setMinimumSize( QSize( 0, 22 ) );
    buttonDefaultPalette->setMaximumSize( 16777215, 16777215) ;

    PaletteCfgDesignLayout->addWidget( buttonDefaultPalette, 1, 1, 1, 2 );

    comboSelect = new QComboBox( this );
    comboSelect->setMinimumSize( QSize( 0, 22 ) );

    PaletteCfgDesignLayout->addWidget( comboSelect, 0, 1 );

    buttonColor = new KColorButton( this );
    buttonColor->setMinimumSize( QSize( 0, 22 ) );

    PaletteCfgDesignLayout->addWidget( buttonColor, 0, 2 );
    languageChange();
    resize( QSize(287, 74).expandedTo(minimumSizeHint()) );
}

/*
 *  Destroys the object and frees any allocated resources
 */
PaletteCfgDesign::~PaletteCfgDesign()
{
    // no need to delete child widgets, Qt does it all for us
}

/*
 *  Sets the strings of the subwidgets using the current
 *  language.
 */
void PaletteCfgDesign::languageChange()
{
    setWindowTitle( tr2i18n( "PaletteCfg" ) );
    labelTitle->setText( tr2i18n( "Title" ) );
    labelValue->setText( tr2i18n( "+3.5V" ) );
    buttonDefaultPalette->setText( tr2i18n( "Default colors" ) );
    comboSelect->clear();
    comboSelect->addItem( tr2i18n( "Background" ) );
    comboSelect->addItem( tr2i18n( "Border" ) );
    comboSelect->addItem( tr2i18n( "Title" ) );
    comboSelect->addItem( tr2i18n( "Value" ) );
    buttonColor->setText( QString() );
}

//#include "palettecfgdesign.moc"
