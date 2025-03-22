/****************************************************************************
** Form implementation generated from reading ui file './lmsensorscfgdesign.ui'
**
** Created: mer aoû 18 23:39:03 2004
**      by: The User Interface Compiler ($Id: qt/main.cpp   3.3.3   edited Nov 24 2003 $)
**
** WARNING! All changes made in this file will be lost!
****************************************************************************/

#include <qvariant.h>
#include <qpushbutton.h>
#include <qtabwidget.h>
#include <qgroupbox.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qcombobox.h>
#include <qcheckbox.h>
#include <kcolorbutton.h>
#include <qframe.h>
#include <qradiobutton.h>
// #include <qlistbox.h>
#include <qbuttongroup.h>
#include <qslider.h>
#include <qlayout.h>
#include <qtooltip.h>
#include <qwhatsthis.h>

#include <klocalizedstring.h>

#include "general.h"
#include "lmsensorscfgdesign.h"


/*
 *  Constructs a LMSensorsCfgDesign as a child of 'parent', with the
 *  name 'name' and widget flags set to 'f'.
 */
LMSensorsCfgDesign::LMSensorsCfgDesign ( SensorsList *lsensors, QWidget* parent,  const QString &name, Qt::WindowFlags fl )
    : QWidget( parent /*, name */, fl )
{
    chip = lsensors;

    qgbRadioTemp = nullptr;
    
    if ( name.isEmpty() )
	setObjectName( "LMSensorsCfgDesign" );

    setMinimumSize( QSize( 530, 360 ) );
    LMSensorsCfgDesignLayout = new QGridLayout( this ); 

    MainTab = new QTabWidget( this );
    MainTab->setMinimumSize( QSize( 422, 295 ) );

    tab = new QWidget( MainTab );
    tabLayout = new QGridLayout( tab ); 

    SensorsTab = new QTabWidget( tab );
    SensorsTab->setMinimumSize( QSize( 272, 276 ) );
    SensorsTab->setTabShape( QTabWidget::Rounded );

    tab_2 = new QWidget( SensorsTab );
    tabLayout_2 = new QGridLayout( tab_2 ); 

    GroupBoxDes = new QGroupBox( tab_2 );
    GroupBoxDes->setAlignment( Qt::Vertical );
//    GroupBoxDes->layout()->setSpacing( 6 );
//    GroupBoxDes->layout()->setMargin( 11 );
/*    GroupBoxDesLayout = new QGridLayout( GroupBoxDes );
    GroupBoxDesLayout->setAlignment( Qt::AlignTop ); */

    layout5 = new QHBoxLayout( GroupBoxDes ); 
    layout5->setAlignment( Qt::AlignTop );

    pixmapSensor = new QLabel( GroupBoxDes );
    pixmapSensor->setScaledContents( true );
    layout5->addWidget( pixmapSensor );

/*    layout4 = new QVBoxLayout( GroupBoxDes ); */
    layout4 = new QVBoxLayout(); 

    TextLabel2_2 = new QLabel( GroupBoxDes );
    layout4->addWidget( TextLabel2_2 );

    editDescription = new QLineEdit( GroupBoxDes );
    layout4->addWidget( editDescription );
    layout5->addLayout( layout4 );

/*    GroupBoxDesLayout->addLayout( layout5, 0, 0 ); */

    tabLayout_2->addWidget( GroupBoxDes, 0, 0 );

    GroupBox2_2_2 = new QGroupBox( tab_2 );    
    GroupBox2_2_2->setAlignment( Qt::Vertical );
//    GroupBox2_2_2->layout()->setSpacing( 6 );
//    GroupBox2_2_2->layout()->setMargin( 11 );
    GroupBox2_2_2Layout = new QGridLayout( GroupBox2_2_2 );
    GroupBox2_2_2Layout->setAlignment( Qt::AlignTop );

    editValue = new QLineEdit( GroupBox2_2_2 );
    editValue->setEnabled( false );
    editValue->setAlignment( Qt::AlignLeft );
    editValue->setModified( true );

    GroupBox2_2_2Layout->addWidget( editValue, 1, 0 );

    TextLabel3_2_2_3_2_2_2 = new QLabel( GroupBox2_2_2 );

    GroupBox2_2_2Layout->addWidget( TextLabel3_2_2_3_2_2_2, 0, 0 );

    TextLabel3_2_4_2_2_2 = new QLabel( GroupBox2_2_2 );
    TextLabel3_2_4_2_2_2->setScaledContents( false );

    GroupBox2_2_2Layout->addWidget( TextLabel3_2_4_2_2_2, 0, 1 );

    editMaxValue = new QComboBox( GroupBox2_2_2 );
    editMaxValue->setEditable( true );
    editMaxValue->setMaxVisibleItems( 12 );

    GroupBox2_2_2Layout->addWidget( editMaxValue, 1, 1 );

    TextLabel1_2_3_2_2 = new QLabel( GroupBox2_2_2 );

    GroupBox2_2_2Layout->addWidget( TextLabel1_2_3_2_2, 0, 2 );

    editMul = new QLineEdit( GroupBox2_2_2 );

    GroupBox2_2_2Layout->addWidget( editMul, 1, 2 );

    TextLabel3_2 = new QLabel( GroupBox2_2_2 );

    GroupBox2_2_2Layout->addWidget( TextLabel3_2, 3, 0 );

    TextLabel3_2_3_2_2_2_2 = new QLabel( GroupBox2_2_2 );

    GroupBox2_2_2Layout->addWidget( TextLabel3_2_3_2_2_2_2, 3, 1 );

    TextLabel1_3_3_2 = new QLabel( GroupBox2_2_2 );

    GroupBox2_2_2Layout->addWidget( TextLabel1_3_3_2, 3, 2 );

    editIdealValue = new QLineEdit( GroupBox2_2_2 );
    editIdealValue->setAlignment( Qt::AlignLeft );

    GroupBox2_2_2Layout->addWidget( editIdealValue, 4, 0 );

    editMinValue = new QComboBox( GroupBox2_2_2 );
    editMinValue->setEditable( true );
    editMinValue->setMaxVisibleItems( 12 );

    GroupBox2_2_2Layout->addWidget( editMinValue, 4, 1 );

    editSum = new QLineEdit( GroupBox2_2_2 );

    GroupBox2_2_2Layout->addWidget( editSum, 4, 2 );
    spacer12 = new QSpacerItem( 21, 21, QSizePolicy::Minimum, QSizePolicy::Expanding );
    GroupBox2_2_2Layout->addItem( spacer12, 5, 1 );
    spacer10 = new QSpacerItem( 20, 5, QSizePolicy::Minimum, QSizePolicy::Fixed );
    GroupBox2_2_2Layout->addItem( spacer10, 2, 1 );

    tabLayout_2->addWidget( GroupBox2_2_2, 1, 0 );
    SensorsTab->addTab( tab_2, QString() );

    tab_3 = new QWidget( SensorsTab );
    tabLayout_3 = new QVBoxLayout( tab_3 ); 

    qgbShowType = new QGroupBox( tab_3 );
//    qgbShowType->setMinimumSize( QSize( 0, 50 ) );
//    qgbShowType->setMaximumSize( QSize( 32767, 50 ) );
    qgbShowType->setAlignment( Qt::Vertical );
//    GroupBox13->layout()->setSpacing( 6 );
//    GroupBox13->layout()->setMargin( 11 );
    GroupBox13Layout = new QGridLayout( qgbShowType );
    GroupBox13Layout->setAlignment( Qt::AlignVCenter );

    qcbShowType = new QComboBox( qgbShowType );
    
    addShowType();

    QLabel *qlShowType = new QLabel( qgbShowType );
    qlShowType->setWordWrap ( true );
    
    qlShowType->setText( qsFL1( "Warning, panels with charts can cause alignment errors between the various panels" ) );

    
/*    qcbShowType->setCursor( QCursor( 0 ) ); */
    qcbShowType->setMaximumSize( QSize( 170, 32767 ) );

    GroupBox13Layout->addWidget( qcbShowType, 0, 0 );
    GroupBox13Layout->addWidget( qlShowType, 1, 0, 1, 2 );
    
    tabLayout_3->addWidget( qgbShowType );

    boxPanelPalette = new QGroupBox( tab_3 );
    boxPanelPalette->setMinimumSize( QSize( 0, 90 ) );
    tabLayout_3->addWidget( boxPanelPalette );
    Spacer4_2 = new QSpacerItem( 20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding );
    tabLayout_3->addItem( Spacer4_2 );
    SensorsTab->addTab( tab_3, QString() );

    tab_4 = new QWidget( SensorsTab );
    tabLayout_4 = new QGridLayout( tab_4 ); 

    GroupBox14 = new QGroupBox( tab_4 );
    GroupBox14->setMinimumSize( QSize( 0, 50 ) );
    GroupBox14->setMaximumSize( QSize( 32767, 50 ) );
    GroupBox14->setAlignment( Qt::Vertical );
//    GroupBox14->layout()->setSpacing( 6 );
//    GroupBox14->layout()->setMargin( 11 );
    GroupBox14Layout = new QGridLayout( GroupBox14 );
    GroupBox14Layout->setAlignment( Qt::AlignVCenter );

    checkShowInDock = new QCheckBox( GroupBox14 );
/*    checkShowInDock->setCursor( QCursor( 0 ) ); */

    GroupBox14Layout->addWidget( checkShowInDock, 0, 0 );

    tabLayout_4->addWidget( GroupBox14, 0, 0 );
    Spacer3_2 = new QSpacerItem( 20, 120, QSizePolicy::Minimum, QSizePolicy::Expanding );
    tabLayout_4->addItem( Spacer3_2, 2, 0 );

    GroupBoxColorDock = new QGroupBox( tab_4 );
    GroupBoxColorDock->setEnabled( true );    
    GroupBoxColorDock->setAlignment( Qt::Vertical );
//    GroupBoxColorDock->layout()->setSpacing( 6 );
//    GroupBoxColorDock->layout()->setMargin( 11 );
    GroupBoxColorDockLayout = new QGridLayout( GroupBoxColorDock );
    GroupBoxColorDockLayout->setAlignment( Qt::AlignTop );

    TextLabel1_2_2_2_2 = new QLabel( GroupBoxColorDock );
    TextLabel1_2_2_2_2->setAlignment( Qt::AlignVCenter | Qt::AlignLeft );

    GroupBoxColorDockLayout->addWidget( TextLabel1_2_2_2_2, 1, 0 );

    colorAlarm = new KColorButton( GroupBoxColorDock );
    colorAlarm->setMinimumWidth ( 100 );
    colorAlarm->setEnabled( true );
    colorAlarm->setColor( QColor( 255, 85, 0 ) );

    GroupBoxColorDockLayout->addWidget( colorAlarm, 1, 1 );

    colorNormal = new KColorButton( GroupBoxColorDock );
    colorNormal->setMinimumWidth ( 100 );
    colorNormal->setEnabled( true );
    colorNormal->setAcceptDrops( true );    
    colorNormal->setColor( QColor( 0, 0, 255 ) );

    GroupBoxColorDockLayout->addWidget( colorNormal, 0, 1 );
    spacer5 = new QSpacerItem( 41, 20, QSizePolicy::Expanding, QSizePolicy::Minimum );
    GroupBoxColorDockLayout->addItem( spacer5, 0, 2 );
    spacer6 = new QSpacerItem( 41, 20, QSizePolicy::Expanding, QSizePolicy::Minimum );
    GroupBoxColorDockLayout->addItem( spacer6, 1, 2 );

    TextLabel1_4_2_2 = new QLabel( GroupBoxColorDock );
    TextLabel1_4_2_2->setAlignment( Qt::AlignVCenter | Qt::AlignLeft );

    GroupBoxColorDockLayout->addWidget( TextLabel1_4_2_2, 0, 0 );

    tabLayout_4->addWidget( GroupBoxColorDock, 1, 0 );
    SensorsTab->addTab( tab_4, QString() );

    tab_5 = new QWidget( SensorsTab );
    tabLayout_5 = new QVBoxLayout( tab_5 ); 

    TextLabel1_3_2_2_2_2 = new QLabel( tab_5 );
    tabLayout_5->addWidget( TextLabel1_3_2_2_2_2 );

    Frame11_2_2_2 = new QFrame( tab_5 );
    Frame11_2_2_2->setFrameShape( QFrame::HLine );
    Frame11_2_2_2->setFrameShadow( QFrame::Sunken );
    tabLayout_5->addWidget( Frame11_2_2_2 );

    layout9 = new QGridLayout(); 

    CheckAllSensors = new QCheckBox( tab_5 );

    layout9->addWidget( CheckAllSensors, 6, 0 );
    spacer9 = new QSpacerItem( 20, 31, QSizePolicy::Minimum, QSizePolicy::Expanding );
    layout9->addItem( spacer9, 7, 0 );

    radioAlarm1 = new QRadioButton( tab_5 );
/*    radioAlarm1->setCursor( QCursor( 0 ) ); */
    radioAlarm1->setChecked( true );

    layout9->addWidget( radioAlarm1, 4, 0 );

    buttonTest = new QPushButton( tab_5 );
    buttonTest->setEnabled( false );

    layout9->addWidget( buttonTest, 5, 1 );

    radioAlarm2 = new QRadioButton( tab_5 );
/*    radioAlarm2->setCursor( QCursor( 0 ) ); */
    radioAlarm2->setChecked( false );

    layout9->addWidget( radioAlarm2, 2, 0 );

    radioAlarm3 = new QRadioButton( tab_5 );
/*    radioAlarm3->setCursor( QCursor( 0 ) ); */

    layout9->addWidget( radioAlarm3, 0, 0 );

    layout6 = new QHBoxLayout(); 
    spacer7 = new QSpacerItem( 31, 20, QSizePolicy::Fixed, QSizePolicy::Minimum );
    layout6->addItem( spacer7 );

    editLaunch = new QLineEdit( tab_5 );
    editLaunch->setEnabled( false );
    layout6->addWidget( editLaunch );

    layout9->addLayout( layout6, 1, 0 );

    layout7 = new QHBoxLayout(); 
    spacer8 = new QSpacerItem( 31, 21, QSizePolicy::Fixed, QSizePolicy::Minimum );
    layout7->addItem( spacer8 );

    editPlay = new QLineEdit( tab_5 );
    editPlay->setEnabled( false );
    layout7->addWidget( editPlay );

    layout9->addLayout( layout7, 3, 0 );
    tabLayout_5->addLayout( layout9 );
    SensorsTab->addTab( tab_5, QString() );

    tabLayout->addWidget( SensorsTab, 0, 1 );

    listSensors = new QListWidget( tab );
    listSensors->setMinimumSize( QSize( 120, 0 ) );
    listSensors->setMaximumSize( QSize( 16777215, 32767 ) );
    listSensors->setLineWidth( 2 );

    tabLayout->addWidget( listSensors, 0, 0 );
    MainTab->addTab( tab, QString() );

    tab_6 = new QWidget( MainTab );
    tabLayout_6 = new QGridLayout( tab_6 ); 

    if ( chip->getClass() != Sensor::sysSensor )
    {
        qgbRadioTemp = new QGroupBox ( tab_6 );

        ButtonGroup5Layout = new QVBoxLayout( qgbRadioTemp );
        ButtonGroup5Layout->setAlignment( Qt::AlignTop );
        
        RadioC = new QRadioButton( tab_6 );
        RadioC->setChecked( true );

        ButtonGroup5Layout->addWidget( RadioC /*, 0, 0 */ );

        RadioF = new QRadioButton( tab_6 );
        RadioF->setMinimumSize( QSize( 0, 0 ) );

        ButtonGroup5Layout->addWidget( RadioF /*, 0, 0 */ );

        RadioK = new QRadioButton( tab_6 );

        ButtonGroup5Layout->addWidget( RadioK /*, 0, 0 */ );

        tabLayout_6->addWidget (qgbRadioTemp, 0, 0, 1, 1, Qt::AlignTop );

//      tabLayout_6->addWidget( tab_6 );

        spacer12_2 = new QSpacerItem( 5, 5, QSizePolicy::Minimum, QSizePolicy::Expanding );

        tabLayout_6->addItem( spacer12_2, 2, 0 );
    }

    groupBox79 = new QGroupBox( tab_6 );
    groupBox79->setAlignment( Qt::Vertical );
//    groupBox79->layout()->setSpacing( 6 );
//    groupBox79->layout()->setMargin( 18 );
    groupBox79Layout = new QGridLayout( groupBox79 );
    groupBox79Layout->setAlignment( Qt::AlignTop );

    SpinUpdateTime = new QDoubleSpinBox( groupBox79 );
    SpinUpdateTime->setSuffix ( qsFL1( "s" ) );
    SpinUpdateTime->setDecimals( 1 );
    SpinUpdateTime->setSingleStep( 0.1 );
    SpinUpdateTime->setMinimum( 0.0 );
    SpinUpdateTime->setValue( 5.0 );

    groupBox79Layout->addWidget( SpinUpdateTime, 0, 0 );

    SliderUpdateTime = new QSlider( groupBox79 );
    SliderUpdateTime->setPageStep( 5 );
    SliderUpdateTime->setSingleStep( 5 );
    SliderUpdateTime->setMinimum( 0 );
    SliderUpdateTime->setMaximum( 600 );
    SliderUpdateTime->setValue( 50 );
    SliderUpdateTime->setOrientation( Qt::Horizontal );

    groupBox79Layout->addWidget( SliderUpdateTime, 0, 1 );

    tabLayout_6->addWidget( groupBox79, 1, 0 );
    MainTab->addTab( tab_6, QString() );

    LMSensorsCfgDesignLayout->addWidget( MainTab, 0, 0 );
    languageChange();
    resize( QSize(438, 344).expandedTo(minimumSizeHint()) );
//    clearWState( WState_Polished );

    // Q_SIGNALS and Q_SLOTS connections
    connect( radioAlarm3, SIGNAL( toggled(bool) ), editLaunch, SLOT( setEnabled(bool) ) );
    connect( radioAlarm2, SIGNAL( toggled(bool) ), editPlay, SLOT( setEnabled(bool) ) );
    connect( radioAlarm1, SIGNAL( toggled(bool) ), buttonTest, SLOT( setDisabled(bool) ) );    
    connect( SliderUpdateTime, SIGNAL( valueChanged( int) ), this, SLOT( slotUpdateTimeSliderValue( int ) ) );
    connect( SpinUpdateTime, SIGNAL( valueChanged( double ) ), this, SLOT( slotUpdateTimeSpinValue( double ) ) );    
}

/*
 *  Destroys the object and frees any allocated resources
 */
LMSensorsCfgDesign::~LMSensorsCfgDesign()
{
    // no need to delete child widgets, Qt does it all for us
}

/*
 *  Sets the strings of the subwidgets using the current
 *  language.
 */
void LMSensorsCfgDesign::languageChange()
{
    setWindowTitle( tr2i18n( "LMSensorsCfgDesign" ) );
    GroupBoxDes->setTitle( QString() );
    TextLabel2_2->setText( tr2i18n( "Description" ) );
    editDescription->setText( QString() );
    GroupBox2_2_2->setTitle( tr2i18n( "Values" ) );
    editValue->setText( QString() );
    TextLabel3_2_2_3_2_2_2->setText( tr2i18n( "Current" ) );
    TextLabel3_2_4_2_2_2->setText( tr2i18n( "Maximum" ) );
    editMaxValue->clear();
    editMaxValue->addItem( tr2i18n( "+1%" ) );
    editMaxValue->addItem( tr2i18n( "+2%" ) );
    editMaxValue->addItem( tr2i18n( "+3%" ) );
    editMaxValue->addItem( tr2i18n( "+4%" ) );
    editMaxValue->addItem( tr2i18n( "+5%" ) );
    editMaxValue->addItem( tr2i18n( "+10%" ) );
    editMaxValue->addItem( tr2i18n( "+15%" ) );
    editMaxValue->addItem( tr2i18n( "+20%" ) );
    editMaxValue->addItem( tr2i18n( "+30%" ) );
    editMaxValue->addItem( tr2i18n( "+40%" ) );
    editMaxValue->addItem( tr2i18n( "+50%" ) );
    TextLabel1_2_3_2_2->setText( tr2i18n( "Multiplier" ) );
    TextLabel3_2->setText( tr2i18n( "Ideal" ) );
    TextLabel3_2_3_2_2_2_2->setText( tr2i18n( "Minimum" ) );
    TextLabel1_3_3_2->setText( tr2i18n( "Addition" ) );
    editIdealValue->setText( QString() );
    editMinValue->clear();
    editMinValue->addItem( tr2i18n( "-1%" ) );
    editMinValue->addItem( tr2i18n( "-2%" ) );
    editMinValue->addItem( tr2i18n( "-3%" ) );
    editMinValue->addItem( tr2i18n( "-4%" ) );
    editMinValue->addItem( tr2i18n( "-5%" ) );
    editMinValue->addItem( tr2i18n( "-10%" ) );
    editMinValue->addItem( tr2i18n( "-15%" ) );
    editMinValue->addItem( tr2i18n( "-20%" ) );
    editMinValue->addItem( tr2i18n( "-30%" ) );
    editMinValue->addItem( tr2i18n( "-40%" ) );
    editMinValue->addItem( tr2i18n( "-50%" ) );
    SensorsTab->setTabText(SensorsTab->indexOf( tab_2 ), tr2i18n( "General" ) );
    
    qgbShowType->setTitle( tr2i18n( "Visible" ) );
    qcbShowType->setCurrentIndex( qcbShowType->findData ( qsFL1( "false" ), ( Qt::UserRole + 1 ) ) );
    
    boxPanelPalette->setTitle( tr2i18n( "Colors" ) );
    SensorsTab->setTabText(SensorsTab->indexOf( tab_3 ), tr2i18n( "Panel" ) );    
    GroupBox14->setTitle( QString() );
    checkShowInDock->setText( tr2i18n( "Visible" ) );
    GroupBoxColorDock->setTitle( tr2i18n( "Colors" ) );
    TextLabel1_2_2_2_2->setText( tr2i18n( "Alarm" ) );
    colorAlarm->setText( QString() );
    colorNormal->setText( QString() );
    TextLabel1_4_2_2->setText( tr2i18n( "Normal" ) );    
    SensorsTab->setTabText(SensorsTab->indexOf( tab_4 ), tr2i18n( "Dock" ) );   
    TextLabel1_3_2_2_2_2->setText( tr2i18n( "On reach alarm value:" ) );
    CheckAllSensors->setText( tr2i18n( "Apply to all sensors" ) );
    radioAlarm1->setText( tr2i18n( "Do nothing" ) );
    buttonTest->setText( tr2i18n( "Test" ) );
    radioAlarm2->setText( tr2i18n( "Play alarm sound" ) );
    radioAlarm3->setText( tr2i18n( "Run command" ) );    
    SensorsTab->setTabText(SensorsTab->indexOf( tab_5 ), tr2i18n( "Alarms" ) );       
    MainTab->setTabText(MainTab->indexOf( tab ), tr2i18n( "Sensors" ) );

    if ( qgbRadioTemp )
    {
        qgbRadioTemp->setTitle( tr2i18n( "Temperatures scale" ) );
        RadioF->setText( tr2i18n( "Fahrenheit" ) );
        RadioC->setText( tr2i18n( "Celsius" ) );
        RadioK->setText( tr2i18n( "Kelvin" ) );
    }

    viewUpdate();

    SpinUpdateTime->setSuffix( tr2i18n( "s" ) );
    MainTab->setTabText(MainTab->indexOf( tab_6 ), tr2i18n( "Preferences" ) );   
}

/***************************************************************************
    view update
 ***************************************************************************/

void LMSensorsCfgDesign::viewUpdate()
{
    double confUpdateInterval, sensorsUpdateInterval;

    QString qsStr, qsStrDef;

    qsStrDef.clear();

    confUpdateInterval = sensorsUpdateInterval = -1.0;

    confUpdateInterval = SpinUpdateTime->value();
// warning, when called from the configuration window it should not take into account the configuration values
    chip->getUpdateInterval ( confUpdateInterval, sensorsUpdateInterval );

    if ( qFuzzyIsNull( confUpdateInterval ) )
        qsStrDef = qsFL1( " ( %1s )" ).arg( sensorsUpdateInterval, 0, 'f', 1 );


    qsStr = tr2i18n( "Update interval%1" ).arg ( qsStrDef );

    groupBox79->setTitle( qsStr );
}

/***************************************************************************
    add show type
 ***************************************************************************/

void LMSensorsCfgDesign::setValueSpinUpdateTime ( double value )
{
    SpinUpdateTime->setValue( value );

    viewUpdate();
}

/***************************************************************************
    add show type
 ***************************************************************************/

void LMSensorsCfgDesign::addShowType()
{
    qcbShowType->insertItem( 0, tr2i18n( "No" ) );
    qcbShowType->insertItem( 1, tr2i18n( "Gauge" ) );
    qcbShowType->insertItem( 2, tr2i18n( "Chart (alpha version)" ) );
    
    qcbShowType->setItemData( 0, qsFL1( "false" ), ( Qt::UserRole + 1 ) );
    qcbShowType->setItemData( 1, qsFL1( "gauge" ), ( Qt::UserRole + 1 ) );
    qcbShowType->setItemData( 2, qsFL1( "chart" ), ( Qt::UserRole + 1 ) );
} // void addShowType()

void LMSensorsCfgDesign::slotUpdateTimeSliderValue( int value )
{
    SpinUpdateTime->setValue( ( value / 10.0 ) );
}

void LMSensorsCfgDesign::slotUpdateTimeSpinValue( double value )
{
    SliderUpdateTime->setValue( ( value * 10.0 ) );

    viewUpdate();
}

//#include "lmsensorscfgdesign.moc"
