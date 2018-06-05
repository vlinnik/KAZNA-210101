/*
 * About.h
 * Внимание! Имя переменной переменной должно совпадать с именем файла
 */

#ifndef About_H_
#define About_H_

#include <widgets.h>
#include "ui_About.h"

class CAbout:
	public QDialog,
	protected Ui::About
{
	Q_OBJECT;
public:
	CAbout(QWidget* parent=NULL);
	virtual ~CAbout();

};

extern CAbout*	About;

#endif /* About_H_ */
