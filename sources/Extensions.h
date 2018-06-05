/*
 * Extensions.h
 * Внимание! Имя переменной переменной должно совпадать с именем файла
 */

#ifndef Extensions_H_
#define Extensions_H_

#include <widgets.h>
#include "ui_Extensions.h"

class CExtensions:
	public QWidget,
	public Ui::Extensions
{
	Q_OBJECT;
    friend class CHome;
public:
	CExtensions(QWidget* parent=NULL);
	virtual ~CExtensions();

};

extern CExtensions*	Extensions;

#endif /* Extensions_H_ */
