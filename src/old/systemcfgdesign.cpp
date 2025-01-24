#include <klocalizedstring.h>
/****************************************************************************
** Form implementation generated from reading ui file './systemcfgdesign.ui'
**
** Created: mer aoû 18 23:39:06 2004
**      by: The User Interface Compiler ($Id: qt/main.cpp   3.3.3   edited Nov 24 2003 $)
**
** WARNING! All changes made in this file will be lost!
****************************************************************************/

#include "systemcfgdesign.h"

#include <qvariant.h>
#include <qpushbutton.h>
#include <qtabwidget.h>
#include <qframe.h>
#include <qgroupbox.h>
#include <qcheckbox.h>
#include <qspinbox.h>
#include <qslider.h>
#include <qlayout.h>
#include <qtooltip.h>
#include <qwhatsthis.h>

/*
 *  Constructs a SystemCfgDesign as a child of 'parent', with the
 *  name 'name' and widget flags set to 'f'.
 */
SystemCfgDesign::SystemCfgDesign( QWidget* parent, const char* name, Qt::WindowFlags fl )
    : QWidget( parent /* , name */ , fl )
{
    if ( !name )
	setObjectName( "SystemCfgDesign" );
    SystemCfgDesignLayout = new QGridLayout( this ); 

    TabWidget = new QTabWidget( this );

    tab = new QWidget( TabWidget );
    tabLayout = new QHBoxLayout( tab ); 

    listSensors = new QListWidget( tab );
    listSensors->setSizePolicy( QSizePolicy( QSizePolicy::Expanding, QSizePolicy::Minimum ) );
    listSensors->setMinimumSize( QSize( 160, 0 ) );
    listSensors->setMaximumSize( QSize( 160, 32767 ) );
    listSensors->setFrameShape( QFrame::StyledPanel );
    listSensors->setFrameShadow( QFrame::Sunken );
    listSensors->setLineWidth( 2 );

    tabLayout->addWidget( listSensors );

    framePanelCfg = new QFrame( tab );
    framePanelCfg->setSizePolicy( QSizePolicy( QSizePolicy::Expanding, QSizePolicy::Minimum ) );
    framePanelCfg->setFrameShape( QFrame::NoFrame );
    framePanelCfg->setFrameShadow( QFrame::Raised );
    framePanelCfgLayout = new QVBoxLayout( framePanelCfg ); 

    GroupBox13 = new QGroupBox( framePanelCfg );
    GroupBox13->setMinimumSize( QSize( 0, 50 ) );
    GroupBox13->setMaximumSize( QSize( 32767, 50 ) );
    GroupBox13->setAlignment( Qt::Vertical );
//    GroupBox13->layout()->setSpacing( 6 );
//    GroupBox13->layout()->setMargin( 11 );
    GroupBox13Layout = new QGridLayout( GroupBox13 );
    GroupBox13Layout->setAlignment( Qt::AlignTop );

    checkShow = new QCheckBox( GroupBox13 );
/*    checkShow->setCursor( QCursor( 0 ) ); */

    GroupBox13Layout->addWidget( checkShow, 0, 0 );
    framePanelCfgLayout->addWidget( GroupBox13 );

    boxPanelPalette = new QGroupBox( framePanelCfg );
    boxPanelPalette->setMinimumSize( QSize( 0, 90 ) );
    framePanelCfgLayout->addWidget( boxPanelPalette );
    Spacer4_2 = new QSpacerItem( 20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding );
    framePanelCfgLayout->addItem( Spacer4_2 );
    tabLayout->addWidget( framePanelCfg );
    TabWidget->addTab( tab, QString("") );
    
    qwTabDock = new QWidget( TabWidget );    
    qglTabDock = new QGridLayout( qwTabDock ); 

    qgbTabDock = new QGroupBox( qwTabDock );
    qgbTabDock->setMinimumSize( QSize( /* 0 */ 300, 50 ) );
    qgbTabDock->setMaximumSize( QSize( 32767, 50 ) );
    qgbTabDock->setAlignment( Qt::Vertical );
    qglShowInDock = new QGridLayout( qgbTabDock );
    qglShowInDock->setAlignment( Qt::AlignVCenter );
    qcbShowInDock = new QCheckBox( qgbTabDock );
    qglShowInDock->addWidget( qcbShowInDock, 0, 0 );
    qsiShowInDock = new QSpacerItem( 21, 21, QSizePolicy::Minimum, QSizePolicy::Expanding );
    qglShowInDock->addItem( qsiShowInDock, 1, 0 );

    TabWidget->addTab( qwTabDock, QString("") );

    
    tab_2 = new QWidget( TabWidget );
    tabLayout_2 = new QVBoxLayout( tab_2 ); 

    GroupBox7 = new QGroupBox( tab_2 );
    GroupBox7->setMinimumSize( QSize( 0, 0 ) );
    GroupBox7->setAlignment( Qt::Vertical );
//    GroupBox7->layout()->setSpacing( 12 );
//    GroupBox7->layout()->setMargin( 12 );
    GroupBox7Layout = new QHBoxLayout( GroupBox7 );
    GroupBox7Layout->setAlignment( Qt::AlignTop );

    SpinUpdateTime = new QDoubleSpinBox( GroupBox7 );
    SpinUpdateTime->setSuffix ( "s" );
    SpinUpdateTime->setDecimals( 1 );
    SpinUpdateTime->setSingleStep( 0.5 );    
    SpinUpdateTime->setMinimum( 0.0 );
    SpinUpdateTime->setValue( 5.0 );
    GroupBox7Layout->addWidget( SpinUpdateTime );

    SliderUpdateTime = new QSlider( GroupBox7 );

    SliderUpdateTime->setPageStep( 5 );
    SliderUpdateTime->setSingleStep( 5 );
    SliderUpdateTime->setMinimum( 0 );
    SliderUpdateTime->setMaximum( 600 );
    SliderUpdateTime->setValue( 50 );
    SliderUpdateTime->setOrientation( Qt::Horizontal );
    
    GroupBox7Layout->addWidget( SliderUpdateTime );
    tabLayout_2->addWidget( GroupBox7 );
    Spacer18 = new QSpacerItem( 20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding );
    tabLayout_2->addItem( Spacer18 );
    TabWidget->addTab( tab_2, QString("") );

    SystemCfgDesignLayout->addWidget( TabWidget, 0, 0 );
    languageChange();
    resize( QSize(334, 240).expandedTo(minimumSizeHint()) );

    // Q_SIGNALS and Q_SLOTS connections
    connect( SliderUpdateTime, SIGNAL( valueChanged( int) ), this, SLOT( slotUpdateTimeSliderValue( int ) ) );
    connect( SpinUpdateTime, SIGNAL( valueChanged( double ) ), this, SLOT( slotUpdateTimeSpinValue( double ) ) );        
}

/*
 *  Destroys the object and frees any allocated resources
 */
SystemCfgDesign::~SystemCfgDesign()
{
    // no need to delete child widgets, Qt does it all for us
}

/*
 *  Sets the strings of the subwidgets using the current
 *  language.
 */
void SystemCfgDesign::languageChange()
{
    setWindowTitle( tr2i18n( "SystemCfgDesign" ) );
    GroupBox13->setTitle( QString() );
    checkShow->setText( tr2i18n( "Visible" ) );
    boxPanelPalette->setTitle( tr2i18n( "Colors" ) );
    TabWidget->setTabText( TabWidget->indexOf( tab ), tr2i18n( "Panels" ) );
    GroupBox7->setTitle( tr2i18n( "Update interval 0 Default" ) );
    SpinUpdateTime->setSuffix( tr2i18n( "s" ) );
    TabWidget->setTabText( TabWidget->indexOf( qwTabDock ), tr2i18n( "Dock" ) );
    qcbShowInDock->setText( tr2i18n( "Visible (experimental)" ) );
    TabWidget->setTabText( TabWidget->indexOf( tab_2 ), tr2i18n( "Preferences" ) );
}

void SystemCfgDesign::slotUpdateTimeSliderValue( int value )
{
    SpinUpdateTime->setValue( ( value / 10.0 ) );        
}

void SystemCfgDesign::slotUpdateTimeSpinValue( double value )
{
    SliderUpdateTime->setValue( ( value * 10.0 ) );        
}

//#include "systemcfgdesign.moc"
