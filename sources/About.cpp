/*
 * About.cpp
 *
 *
 */

#include "About.h"
#include <widgets.h>

CAbout* About=NULL;

CAbout::CAbout(QWidget* parent):QDialog(parent)
{
	setupUi(this);
}
CAbout::~CAbout()
{
	::About=NULL;
}
