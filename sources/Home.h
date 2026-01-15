/*
 * Home.h
 * Не менять имя объекта и не переименовывать файл
 */

#ifndef Home_H_
#define Home_H_

#include <widgets.h>
#include "ui_Home.h"
#include <QKeyEvent>

class CHome:
	public QMainWindow,
	public Ui::Home
{
	Q_OBJECT;
public:
	CHome(QWidget* parent=NULL);
	virtual ~CHome();
	
	void setupMixersContextMenu();
	void setupContainersContextMenu();
	void setupDosatorsContextMenu();
	
protected Q_SLOTS:
	void 	about();
	void	changed();
	void	loadingDefaults(bool);
    void    onSave();
    void    onManualToggle(bool);
	
	void	onKeyboardMode(bool);
protected:
	virtual void	keyPressEvent(QKeyEvent* event);
	virtual void	keyReleaseEvent(QKeyEvent* event);
	virtual void	closeEvent(QCloseEvent* event);
};

extern CHome*	Home;

#endif /* Home_H_ */
