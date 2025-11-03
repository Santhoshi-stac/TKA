#include "testcallback.h"



#include "vtkAlgorithmOutput.h"
#include "vtkImageActor.h"
#include "vtkImageMapper3D.h"

void TestCallback::Execute(vtkObject* caller, unsigned long ev, void* callData)
{
    bool updated = false;

    vtkImagePlaneWidget* ipw = dynamic_cast<vtkImagePlaneWidget*>(caller);
    if (ipw)
    {
        qDebug() << "cbk ipw";

        double pos1[3];
        ipw->GetCenter(pos1);

        for (int i = 0; i < 3; i++)
        {
            this->IPW[i]->SetSlicePosition(pos1[i]);
            this->RCW[i]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(pos1);
        }

        updated = true;
    }

    vtkResliceCursorWidget* rcw = dynamic_cast<vtkResliceCursorWidget*>(caller);
    if (rcw)
    {
        qDebug() << "cbk rcw";

        auto* rep = dynamic_cast<vtkResliceCursorLineRepresentation*>(rcw->GetRepresentation());
        if (rep)
        {
            vtkResliceCursor* rc = rep->GetResliceCursorActor()->GetCursorAlgorithm()->GetResliceCursor();
            for (int i = 0; i < 3; i++)
            {
                auto* ps = static_cast<vtkPlaneSource*>(this->IPW[i]->GetPolyDataAlgorithm());
                ps->SetNormal(rc->GetPlane(i)->GetNormal());
                ps->SetCenter(rc->GetPlane(i)->GetOrigin());

                this->IPW[i]->UpdatePlacement();
            }
            updated = true;
        }
    }

    if (updated)

    {
        qDebug() << "cbk updated";

        // Emit only once per full update cycle
        emit cutteraxial();

        // Batch render instead of individually
        for (int i = 0; i < 3; ++i)
        {
            this->RCW[i]->Render();
            this->IPW[i]->GetInteractor()->GetRenderWindow()->Render();
        }

        qDebug() << "callback img plane move";
    }

    if(!updated){
        qDebug() << "cbk not updated";

        vtkResliceImageViewer* changedViewer = static_cast<vtkResliceImageViewer*>(caller);

        double* center = changedViewer->GetResliceCursor()->GetCenter();


        sliceCenter1_coronal =this-> RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor()->GetCenter();
        sliceCenter2_sagittal=this-> RCW[1]->GetResliceCursorRepresentation()->GetResliceCursor()->GetCenter();
        sliceCenter3_axial =this->RCW[2]->GetResliceCursorRepresentation()->GetResliceCursor()->GetCenter();

        if (changedViewer == this->RIV[2]) {

            qDebug() << "changedViewer riv[2]";

            this->sliceChangeByaxial(center);
        }
        if (changedViewer == this->RIV[0]) {

            qDebug() << "changedViewer riv[0]";

            this->sliceChangeBycoronal(center);
        }
        if (changedViewer == this->RIV[1]) {

            qDebug() << "changedViewer riv[1]";

            this->sliceChangeBysagital(center);
        }
    }
    this->RCW[0]->Render();
    this->RCW[1]->Render();
    this->RCW[2]->Render();

    this->IPW[0]->GetInteractor()->GetRenderWindow()->Render();
    this->IPW[1]->GetInteractor()->GetRenderWindow()->Render();
    this->IPW[2]->GetInteractor()->GetRenderWindow()->Render();
}
