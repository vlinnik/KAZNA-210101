/*
 * Extensions.cpp
 *
 *
 */

#include "Extensions.h"
#include <widgets.h>

CExtensions* Extensions=NULL;

CExtensions::CExtensions(QWidget* parent):QWidget(parent)
{
	setupUi(this);
}
CExtensions::~CExtensions()
{

}
