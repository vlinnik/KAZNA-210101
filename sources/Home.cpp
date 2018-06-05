/*
 * Home.cpp
 *
 *
 */

#include "Home.h"
#include <Container.h>
#include <Factory.h>
#include <Mixer.h>
#include <widgets.h>

#include <QMessageBox>
#include <QGraphicsView>
#include <QDockWidget>
#include <QSignalMapper>
#include <QSettings>
#include <QDebug>

#define ORG "etalon"
#define APP "bsu"

CHome* Home=NULL;

#ifdef _WIN32
extern "C" __declspec(dllimport) Factory* concrete6;
#else
extern "C"  Factory* concrete6;
#endif

CHome::CHome(QWidget* parent):QMainWindow(parent)
{
	setupUi(this);	
	concrete6->setMainWindow(this);
	show();
	raise();
	
	setupMixersContextMenu();
	setupContainersContextMenu();
	setupDosatorsContextMenu();

	changed();

    connect(concrete6,SIGNAL(manualToggle(bool)),SLOT(onManualToggle(bool)));
	connect(concrete6,SIGNAL(changed()),SLOT(changed()));
	connect(concrete6,SIGNAL(loadingDefaults(bool)),SLOT(loadingDefaults(bool)));
	toolBar->addWidget(Extensions);
	
	connect(keyboardMode,SIGNAL(toggled(bool)),SLOT(onKeyboardMode(bool)));
}
CHome::~CHome()
{
}

void CHome::onKeyboardMode(bool on)
{
	if(on)
		grabKeyboard();
	else
		releaseKeyboard();
}

void CHome::keyPressEvent(QKeyEvent *event)
{
	
	if(keyboardMode->isChecked())
	{
		//управление загрузкой
		{
			QAbstractButton* buttons[]={open_1,open_2,open_3,open_4,open_5,open_6,open_7,
				open_8,vibrator_1,vibrator_2,vibrator_3,vibrator_4
			};
			quint32 keys[]={81,87,69,82,84,89,85,73,79,80};
			quint32 ru_keys[]={1049,1062,1059,1050,1045,1053,1043,1064,1065,1047};
			int max = qMin(sizeof(keys)/sizeof(keys[0]),sizeof(buttons)/sizeof(buttons[0]));
			
			for(int i=0;i<max;i++)
			{
				if( keys[i]==event->key() || ru_keys[i]==event->key() )
				{
					buttons[i]->setDown(true);
					buttons[i]->setProperty("manual",true);
				}
			}
		}
		//управление выгрузкой и смесителем
		{
			QAbstractButton* buttons[]={unload_1,unload_2,unload_3,unload_4,mixer_open_1};
			quint32 keys[]={65,83,68,70,71,72,74,75,76,59,39,92};
			quint32 ru_keys[]={1060,1067,1042,1040,1055,1056,1054,1051,1044,1046,1069,1025};

			int max = qMin(sizeof(keys)/sizeof(keys[0]),sizeof(buttons)/sizeof(buttons[0]));
			
			for(int i=0;i<max;i++)
			{
				if(keys[i]==event->key() || ru_keys[i]==event->key())
					buttons[i]->setChecked(!buttons[i]->isChecked());
			}
		}
	}
		
	QMainWindow::keyPressEvent(event);
}
void CHome::keyReleaseEvent(QKeyEvent *event)
{
	if(keyboardMode->isChecked())
	{
		//управление загрузкой
		QAbstractButton* buttons[]={open_1,open_2,open_3,open_4,open_5,open_6,open_7,
			open_8,vibrator_1,vibrator_2,vibrator_3,vibrator_4
		};
		quint32 keys[]={81,87,69,82,84,89,85,73,79,80};
		quint32 ru_keys[]={1049,1062,1059,1050,1045,1053,1043,1064,1065,1047};
		int max = qMin(sizeof(keys)/sizeof(keys[0]),sizeof(buttons)/sizeof(buttons[0]));

		for(int i=0;i<max;i++)
		{
			if( (keys[i]==event->key() || ru_keys[i]==event->key()) && event->modifiers()!=Qt::ShiftModifier)
			{
				buttons[i]->setDown(false);
				buttons[i]->setProperty("manual",false);
			}
		}
	}

	QMainWindow::keyReleaseEvent(event);
}

void CHome::about()
{
	About->exec();
}

void CHome::onSave()
{
    QSettings settings(ORG,APP);
    {
        QSpinBox* conf[]={};
        for(int i=0;i<sizeof(conf)/sizeof(conf[0]);i++)
            settings.setValue(conf[i]->objectName(),conf[i]->value());
    }
    {
        QCheckBox* conf[]={};
        for(int i=0;i<sizeof(conf)/sizeof(conf[0]);i++)
            settings.setValue(conf[i]->objectName(),conf[i]->isChecked());
    }
}
void CHome::onManualToggle(bool manual)
{
    QAbstractButton* buttons[]={unload_1,unload_2,unload_3,unload_4,mixer_open_1};
    
    if(!manual)
        for(int i=0;i<sizeof(buttons)/sizeof(buttons[0]);i++)
        {
            buttons[i]->setChecked(false);
            buttons[i]->setDown(false);
        }
}
void CHome::loadingDefaults(bool active)
{
	static bool last = false;
	if(active!=last && last)
	{
		QSettings settings(ORG,APP);
        {
            QSpinBox* conf[]={};
            for(int i=0;i<sizeof(conf)/sizeof(conf[0]);i++)
                if(settings.contains(conf[i]->objectName()))
                    conf[i]->setValue(settings.value(conf[i]->objectName()).toInt());
        }
        {
            QCheckBox* conf[]={};
            for(int i=0;i<sizeof(conf)/sizeof(conf[0]);i++)
                conf[i]->setChecked(settings.value(conf[i]->objectName()).toBool());
        }
	}
	last=active;
}

void CHome::changed()
{
	QLabel* components[]={component_1,component_2,component_3,component_4,component_8,component_7,component_6,component_5};
	QList<Container*> containers=concrete6->containers();
	for(int i=0;i<qMin(containers.size(),(int)(sizeof(components)/sizeof(QLabel*)));i++)
	{
		components[i]->setText(containers[i]->component);
	}
}


void CHome::setupMixersContextMenu()
{
	QSignalMapper* mixerContextMenu = new QSignalMapper(this);
	QWidget* mixers[]={mixer_1};
	for(int i=0;i<sizeof(mixers)/sizeof(mixers[0]);i++)
	{
		mixerContextMenu->setMapping(mixers[i],i);
		connect(mixers[i],SIGNAL(customContextMenuRequested ( const QPoint&)),mixerContextMenu,SLOT(map()));
	}
	connect(mixerContextMenu,SIGNAL(mapped(int)),concrete6,SLOT(mixerPreferences(int)));
}
void CHome::setupContainersContextMenu()
{
	QSignalMapper* containersContextMenu = new QSignalMapper(this);
	QWidget* containers[]={container_1,container_2,container_3,container_4,container_8,container_7,container_6,container_5};
							
	for(int i=0;i<sizeof(containers)/sizeof(containers[0]);i++)
	{
		containersContextMenu->setMapping(containers[i],i);
		connect(containers[i],SIGNAL(customContextMenuRequested ( const QPoint&)),containersContextMenu,SLOT(map()));
	}
	connect(containersContextMenu,SIGNAL(mapped(int)),concrete6,SLOT(containerPreferences(int)));
}
void CHome::setupDosatorsContextMenu()
{
	QSignalMapper* dosatorsContextMenu = new QSignalMapper(this);
	QWidget* dosators[]={dosator_1,dosator_2,dosator_3,dosator_4};
	for(int i=0;i<sizeof(dosators)/sizeof(dosators[0]);i++)
	{
		dosatorsContextMenu->setMapping(dosators[i],i);
		connect(dosators[i],SIGNAL(customContextMenuRequested ( const QPoint&)),dosatorsContextMenu,SLOT(map()));
	}
	connect(dosatorsContextMenu,SIGNAL(mapped(int)),concrete6,SLOT(dosatorPreferences(int)));
}


