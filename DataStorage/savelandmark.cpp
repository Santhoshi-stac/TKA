#include "savelandmark.h"

//---------divya added-----------
// Initialize the static variable
QHash<QString, QVector<double>> savelandmark::m_PlanningPoints;
//------------------------------

// Constructor
savelandmark::savelandmark(QWidget *parent) : QWidget(parent)
{
    // Initialize root only once
    root = vtkSmartPointer<vtkXMLDataElement>::New();
    root->SetName("PickedPoints");
    // Initialize root only once
    rootdummy = vtkSmartPointer<vtkXMLDataElement>::New();
    rootdummy->SetName("PickedPoints");

    // Set default values
    myvtk_bone = "Femur";
    myvtk_anatomyid = 1;
    myvtk_anatomy = "Hip Centre"; //

    const std::string& filename = "Landmark.xml";
    QFile fileq(filename.c_str());

    const std::string& filenamedummy = "LandmarkDummy.xml";
    QFile fileqd(filenamedummy.c_str());

    // Create a QDomDocument object to load the XML content
    QDomDocument doc;
    if (!doc.setContent(&fileq)) {
        qWarning() << "Failed to load XML content.";
        fileq.close();
        return;
    }

    // Close the file after reading
    fileq.close();
    // Find all elements with x, y, z attributes (regardless of the tag name)
    // Find all 'Point' elements
    QDomNodeList elements = doc.documentElement().childNodes();

    for (int i = 0; i < elements.count(); ++i) {
        QDomElement point = elements.at(i).toElement();

        // Set x, y, and z attributes to 0
        point.setAttribute("x", "0");
        point.setAttribute("y", "0");
        point.setAttribute("z", "0");
    }

    // Save the modified XML back to a new file
    QFile outFile("Landmark.xml");  // Path for the output XML file
    if (!outFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Could not open the file for writing.";
    }

    QTextStream outStream(&outFile);
    doc.save(outStream, 4);  // 4 is the indentation level for saving
    outFile.close();

    //const std::string& filename = "Landmark.xml";
    //QFile fileq(filename.c_str());
    if (fileq.exists()) {
        root = xmlUtilities->ReadElementFromFile(filename.c_str());
        //        qDebug() << "Existing XML file loaded.";
    }

    if (fileqd.exists()) {
        rootdummy = xmlUtilities->ReadElementFromFile(filenamedummy.c_str());
        //        qDebug() << "Existing XML file loaded.";
    }

}

void savelandmark::slotLandmarkPoint(std::array<double, 3> point)
{
    qDebug() << "slotLandmarkPoint in savelandmark " << point[0] << point[1] << point[2];
    landmarkPoint[0] = point[0];
    landmarkPoint[1] = point[1];
    landmarkPoint[2] = point[2];

    writeXML();
    writeDummyXML();

    //-----------Divya Added------------
    coordVec[0] = point[0];
    coordVec[1] = point[1];
    coordVec[2] = point[2];
    trimmed_anatomyname = myvtk_anatomy.trimmed();
    savelandmark::m_PlanningPoints.insert(trimmed_anatomyname, coordVec);
    //----------------------------
}

void savelandmark::writeXML()
{
    const std::string& filename = "Landmark.xml";
    QDir dir(QDir::currentPath());

    bool entryExists = false;
    vtkXMLDataElement* existingPointElement = nullptr;

    // Check if an entry with the same anatomy ID and bone name already exists in XML
    for (int i = 0; i < root->GetNumberOfNestedElements(); ++i) {
        vtkXMLDataElement* element = root->GetNestedElement(i);

        if (element->GetAttribute("anatomyid") && element->GetAttribute("bone_name")) {
            int existingAnatomyID = 0;
            std::string existingBoneName = element->GetAttribute("bone_name");

            element->GetScalarAttribute("anatomyid", existingAnatomyID);

            // Check both bone name and anatomy ID for a match
            if (existingAnatomyID == myvtk_anatomyid && existingBoneName == myvtk_bone.toStdString()) {
                //                qDebug() << "Matching bone and anatomy ID found.";
                entryExists = true;
                existingPointElement = element;
                break;
            }
        }
    }

    // Writing to XML file
    if (entryExists) {
        // Overwrite the existing entry
        existingPointElement->SetAttribute("bone_name", myvtk_bone.toStdString().c_str());
        existingPointElement->SetIntAttribute("anatomyid", myvtk_anatomyid);
        existingPointElement->SetAttribute("anatomy", myvtk_anatomy.toStdString().c_str());
        existingPointElement->SetDoubleAttribute("x", landmarkPoint[0]);
        existingPointElement->SetDoubleAttribute("y", landmarkPoint[1]);
        existingPointElement->SetDoubleAttribute("z", landmarkPoint[2]);
        //        qDebug() << "Updated existing point for bone: " << myvtk_bone << ", anatomy ID: " << myvtk_anatomyid;
    }
    else {
        // Add a new point element since no matching entry was found
        int pointID = root->GetNumberOfNestedElements() + 1;
        vtkSmartPointer<vtkXMLDataElement> pointElement = vtkSmartPointer<vtkXMLDataElement>::New();
        std::string label = "Point" + std::to_string(pointID);
        pointElement->SetName(label.c_str());

        pointElement->SetAttribute("bone_name", myvtk_bone.toStdString().c_str());
        pointElement->SetIntAttribute("anatomyid", myvtk_anatomyid);
        pointElement->SetAttribute("anatomy", myvtk_anatomy.toStdString().c_str());
        pointElement->SetDoubleAttribute("x", landmarkPoint[0]);
        pointElement->SetDoubleAttribute("y", landmarkPoint[1]);
        pointElement->SetDoubleAttribute("z", landmarkPoint[2]);

        root->AddNestedElement(pointElement);

        //        qDebug() << "Added new point for bone: " << myvtk_bone << ", anatomy ID: " << myvtk_anatomyid;
    }


    // Write the updated root to the XML file
    xmlUtilities->WriteElementToFile(root, filename.c_str());

    // saving values to struct
    annotationValues values;
    values.bone_name = myvtk_bone;
    values.anatomyid = myvtk_anatomyid;
    values.anatomy = myvtk_anatomy;
    values.x = landmarkPoint[0];
    values.y = landmarkPoint[1];
    values.z = landmarkPoint[2];

    valuesList.append(values);

    noofannotations+=1;
    if (noofannotations==16)
    {
        emit annotationcompletesignal(noofannotations);
        qDebug()<<"slotLandmarkFeatures"<<noofannotations;
    }
}





void savelandmark::writeDummyXML()
{
    const std::string& filename = "LandmarkDummy.xml";
    QDir dir(QDir::currentPath());
 bool entryExists = false;

    vtkXMLDataElement* existingPointElement = nullptr;

    // Check if an entry with the same anatomy ID and bone name already exists in XML
    for (int i = 0; i < rootdummy->GetNumberOfNestedElements(); ++i) {
        vtkXMLDataElement* element = rootdummy->GetNestedElement(i);

        if (element->GetAttribute("anatomyid") && element->GetAttribute("bone_name")) {
            int existingAnatomyID = 0;
            std::string existingBoneName = element->GetAttribute("bone_name");

            element->GetScalarAttribute("anatomyid", existingAnatomyID);

            // Check both bone name and anatomy ID for a match
            if (existingAnatomyID == myvtk_anatomyid && existingBoneName == myvtk_bone.toStdString()) {
                //                qDebug() << "Matching bone and anatomy ID found.";
                 entryExists = true;
                existingPointElement = element;
                break;
            }
        }
    }


    // Writing to XML file
    if (entryExists) {
        // Overwrite the existing entry
        existingPointElement->SetAttribute("bone_name", myvtk_bone.toStdString().c_str());
        existingPointElement->SetIntAttribute("anatomyid", myvtk_anatomyid);
        existingPointElement->SetAttribute("anatomy", myvtk_anatomy.toStdString().c_str());
        existingPointElement->SetDoubleAttribute("x", landmarkPoint[0]);
        existingPointElement->SetDoubleAttribute("y", landmarkPoint[1]);
        existingPointElement->SetDoubleAttribute("z", landmarkPoint[2]);
        //        qDebug() << "Updated existing point for bone: " << myvtk_bone << ", anatomy ID: " << myvtk_anatomyid;
    }
    else {
        // Add a new point element since no matching entry was found
        int pointID = rootdummy->GetNumberOfNestedElements() + 1;
        vtkSmartPointer<vtkXMLDataElement> pointElement = vtkSmartPointer<vtkXMLDataElement>::New();
        std::string label = "Point" + std::to_string(pointID);
        pointElement->SetName(label.c_str());

        pointElement->SetAttribute("bone_name", myvtk_bone.toStdString().c_str());
        pointElement->SetIntAttribute("anatomyid", myvtk_anatomyid);
        pointElement->SetAttribute("anatomy", myvtk_anatomy.toStdString().c_str());
        pointElement->SetDoubleAttribute("x", landmarkPoint[0]);
        pointElement->SetDoubleAttribute("y", landmarkPoint[1]);
        pointElement->SetDoubleAttribute("z", landmarkPoint[2]);

        rootdummy->AddNestedElement(pointElement);
    }

        //        qDebug() << "Added new point for bone: " << myvtk_bone << ", anatomy ID: " << myvtk_anatomyid;



    // Write the updated root to the XML file
    xmlUtilities->WriteElementToFile(rootdummy, filename.c_str());

    // saving values to struct
    annotationValues values;
    values.bone_name = myvtk_bone;
    values.anatomyid = myvtk_anatomyid;
    values.anatomy = myvtk_anatomy;
    values.x = landmarkPoint[0];
    values.y = landmarkPoint[1];
    values.z = landmarkPoint[2];

    valuesList.append(values);


}



void savelandmark::slotLandmarkFeatures(QString bone_name, int anatomyid, const QString &anatomy)
{
    qDebug() << "slotLandmarkFeatures in savelandmark class** " << bone_name << anatomyid << anatomy;
    myvtk_bone = bone_name;
    myvtk_anatomyid = anatomyid;
    myvtk_anatomy = anatomy;

}

