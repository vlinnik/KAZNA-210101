/*
 * STARTUP_HEADERS
 */
#include <About.h>
#include <Extensions.h>
#include <Home.h>
/*
 * END STARTUP_HEADERS
 */
extern "C"
void startupGUI(QWidget* parent)
{
	About=new CAbout(parent);
	Extensions=new CExtensions(parent);
	Home=new CHome(parent);
}

extern "C"
void terminateGUI()
{
	if(About!=NULL)delete About;
	if(Extensions!=NULL)delete Extensions;
	if(Home!=NULL)delete Home;
}
