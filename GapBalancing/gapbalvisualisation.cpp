#include "gapbalvisualisation.h"


GapBalVisualisation::GapBalVisualisation(QWidget *parent) : QWidget(parent)
{
     SPDLOG_INFO("GapBalVisualisation ");
    qDebug()<<"ctor GapBalVisualisation";
}

void GapBalVisualisation::loadstl()
{

}

void GapBalVisualisation::setActors(vtkActor *actor1, vtkActor *actor2, vtkActor *actor3, vtkActor *actor4, vtkActor *actor5, vtkActor *actor6)
{
      SPDLOG_INFO("setActors in gapbal viz ");
    qDebug()<<"setActors in gapbal viz";
    m_pvtkActor1 = actor1;
    m_pvtkActor2 = actor4;
    m_pvtkActor3 = actor2;
    m_pvtkActor4 = actor5;
    m_pvtkActor5 = actor3;
    m_pvtkActor6 = actor6;
}

void GapBalVisualisation::setRenderers(vtkRenderer *ren1, vtkRenderer *ren2, vtkRenderer *ren3)
{
     SPDLOG_INFO("setRenderers in gapbal viz");
    qDebug()<<"setRenderers in gapbal viz";

    m_pvtkRenderer1 = ren1;
    m_pvtkRenderer2 = ren2;
    m_pvtkRenderer3 = ren3;

}


void GapBalVisualisation::slotpatientfirsttime(bool firsttime)
{
     SPDLOG_INFO("slotpatientfirsttime in gapbal viz");
    m_bpatientfirsttime = firsttime;
}


void GapBalVisualisation::slotimagelessreg(bool firsttime)
{
     SPDLOG_INFO("slotimagelessreg in gapbal viz");
    imagelessregdone = firsttime;
}






