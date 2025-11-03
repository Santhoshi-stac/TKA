// CommonStorage.h
#ifndef COMMONSTORAGE_H
#define COMMONSTORAGE_H

#include <QVector>
#include <QDebug>


class CommonStorage {
public:

    static CommonStorage& instance() {
        static CommonStorage storage;
        return storage;
    }


    void reset() {
        a = b = c = d = e = f = g = h = i = j = k = l = 0.0;
    }

    double get_native_varus() const{

        return a;
    }

    double get_native_angle() const {
        return b;
    }

    double get_corrected_varus() const
    {
        return c;
    }

    double get_corrected_angle() const
    {
        return d;
    }

    double get_flex_med() const
    {
        return e;
    }

    double get_flex_lat() const
    {
        return f;
    }

    double get_ext_med() const
    {
        return g;
    }

    double get_ext_lat() const
    {
        return h;
    }


    double get_flex_med_final() const
    {
        return i;
    }

    double get_flex_lat_final() const
    {
        return j;
    }

    double get_ext_med_final() const
    {
        return k;
    }

    double get_ext_lat_final() const
    {
        return l;
    }

    double get_native_varus_tibia() const{

        return m;
    }

    double get_flexionangle() const{

        return o;
    }

    double get_pslope() const{

        return q;
    }

    double get_FemurRotation() const{

        return s;
    }

    double get_TibiaRotation() const{

        return u;
    }


    QString get_FemurvarusvalgusType() const{

        return w;
    }

    QString get_TibiavarusvalgusType() const{

        return x;
    }


    QString get_FemurRotationType() const{

        return y;
    }

    QString get_TibiaRotationType() const{

        return z;
    }


    void setValues_native_deformity(double valA, double valB) {
        a = valA;
        b = valB;
    }
    void setValues_corrected_deformity(double valC, double valD) {
        c = valC;
        d = valD;
    }

    void setValues_flexion_laxity(double valE, double valF) {
        e = valE;
        f = valF;
    }
    void setValues_extension_laxity(double valG, double valH) {
        g = valG;
        h = valH;
    }


    void setValues_flexion_laxity_finalgap(double valE, double valF) {
        i = valE;
        j = valF;
    }
    void setValues_extension_laxity_finalgap(double valG, double valH) {
        k = valG;
        l = valH;
    }

    void setValues_tibia_deformity(double valI, double valJ) {
        m = valI;
        n = valJ;
    }

    void setflexionangle(double valK, double valL) {
        o = valK;
        p = valL;
    }

    void setpslope(double valM, double valN) {
        q = valM;
        r = valN;
    }

    void setFemurRotation(double valO, double valP) {
        s = valO;
        t = valP;
    }

    void setTibiaRotation(double valQ, double valR) {
        u = valQ;
        v = valR;
    }

    void setVarusValgusTypeFemur(QString valS){
        w = valS;
    }

    void setVarusValgusTypeTibia(QString valT){
        x = valT;
    }
    void setFemurRotationType(QString valU){
        y = valU;
    }

    void setTibiaRotationType(QString valV){
        z = valV;
    }


    //added by athiyaman - 18/07/25
    void setValues_femur_resection(double val1, double val2, double val3, double val4) {
        femur_medial_distal = val1;
        femur_lateral_distal = val2;
        femur_medial_posterior = val3;
        femur_lateral_posterior = val4;
        qDebug() << "resection femur values set in cs..";

    }

    //added by athiyaman - 18/07/25
    void setValues_tibia_resection(double val1, double val2) {
        tibia_medial = val1;
        tibia_lateral = val2;
        qDebug() << "resection tibia values set in cs..";
    }


    void setValues_resection(double femurMedialDistalResDepth,double femurLateralDistalResDepth,
                             double tibiaMedialResDepth, double tibiaLateralResDepth,
                             double femurMedialPosteriorResDepth, double femurLateralPosteriorResDepth,
                             double varusValgusResVal, double flexionExtensionResVal,
                             double internalExternalResVal, double pSlopeResVal)
    {
        qDebug() << "setValues_resection"<<femur_medial_distal<<femur_lateral_distal<<femur_medial_posterior<<femur_lateral_posterior
                 <<tibia_medial<<tibia_lateral;

        femur_medial_distal = femurMedialDistalResDepth;
        femur_lateral_distal = femurLateralDistalResDepth;
        femur_medial_posterior = femurMedialPosteriorResDepth;
        femur_lateral_posterior = femurLateralPosteriorResDepth;

        tibia_medial = tibiaMedialResDepth;
        tibia_lateral = tibiaLateralResDepth;
    }

    double get_femur_med_distal_depth() const
    {
        return femur_medial_distal;
    }
    double get_femur_lat_distal_depth() const
    {
        return femur_lateral_distal;
    }
    double get_femur_med_post_depth() const
    {
        return femur_medial_posterior;
    }
    double get_femur_lat_post_depth() const
    {
        return femur_lateral_posterior;
    }
    double get_tib_med_distal_depth() const
    {
        return tibia_medial;
    }
    double get_tib_lat_distal_depth() const
    {
        return tibia_lateral;
    }










    //added by athiyaman - 18/07/25
    void set_PID(double PID)
    {
        patient_ID = PID;
        qDebug()<< " Set patientID in common data storage"<<patient_ID;
    }

    //added by athiyaman - 18/07/25
    double get_PID(){
        qDebug()<<"get_PID in cds"<<patient_ID;
        return  patient_ID;
    }
















    // Save landmarks as a C-style 2D array
    void save_landmarks(const double landmarks_array[16][3]) {
        for (int i = 0; i < 16; ++i) {
            for (int j = 0; j < 3; ++j) {
                final_landmarks[i][j] = landmarks_array[i][j];
            }
        }
    }

    // Save flexed landmarks as a C-style 2D array
    void save_flexed_landmarks(const double landmarks_array[16][3]) {
        for (int i = 0; i < 16; ++i) {
            for (int j = 0; j < 3; ++j) {
                flexed_femur_landmarks[i][j] = landmarks_array[i][j];
            }
        }
    }

    // Get saved landmarks
    void get_saved_landmarks(double landmarks_array[16][3]) const {
        for (int i = 0; i < 16; ++i) {
            for (int j = 0; j < 3; ++j) {
                landmarks_array[i][j] = final_landmarks[i][j];
            }
        }
    }

    // Get saved flexed landmarks
    void get_saved_flexed_landmarks(double landmarks_array[16][3]) const {
        for (int i = 0; i < 16; ++i) {
            for (int j = 0; j < 3; ++j) {
                landmarks_array[i][j] = flexed_femur_landmarks[i][j];
            }
        }
    }



    // Plane data
    void save_plane_data(const double distalOrigin[3], const double distalPoint1[3], const double distalPoint2[3], const double posteriorOrigin[3], const double posteriorPoint1[3], const double posteriorPoint2[3]
    ,const double AntOrigin[3], const double AntPoint1[3], const double AntPoint2[3]
    ,const double AntDisChamferOrigin[3], const double AntDisChamferPoint1[3], const double AntDisChamferPoint2[3],
    const double AntPosChamferOrigin[3], const double AntPosChamferPoint1[3], const double AntPosChamferPoint2[3])
    {
        for (int i = 0; i < 3; ++i) {
            distal_origin[i] = distalOrigin[i];
            distal_point1[i] = distalPoint1[i];
            distal_point2[i] = distalPoint2[i];
            posterior_origin[i] = posteriorOrigin[i];
            posterior_point1[i] = posteriorPoint1[i];
            posterior_point2[i] = posteriorPoint2[i];

            ant_origin[i] = AntOrigin[i];
            ant_point1[i] = AntPoint1[i];
            ant_point2[i] = AntPoint2[i];

            antDistalChamfer_origin[i] = AntDisChamferOrigin[i];
            antDistalChamfer_point1[i] = AntDisChamferPoint1[i];
            antDistalChamfer_point2[i] = AntDisChamferPoint2[i];


            antPosChamfer_origin[i] = AntPosChamferOrigin[i];
            antPosChamfer_point1[i] = AntPosChamferPoint1[i];
            antPosChamfer_point2[i] = AntPosChamferPoint2[i];


        }

        qDebug() << "=== Femur Plane Data Saved in CommonStorage ===";
        qDebug() << "Distal Plane:";
        qDebug() << "Origin: (" << distal_origin[0] << "," << distal_origin[1] << "," << distal_origin[2] << ")";
        qDebug() << "Point 1: (" << distal_point1[0] << "," << distal_point1[1] << "," << distal_point1[2] << ")";
        qDebug() << "Point 2: (" << distal_point2[0] << "," << distal_point2[1] << "," << distal_point2[2] << ")";

        qDebug() << "Posterior Plane:";
        qDebug() << "Origin: (" << posterior_origin[0] << "," << posterior_origin[1] << "," << posterior_origin[2] << ")";
        qDebug() << "Point 1: (" << posterior_point1[0] << "," << posterior_point1[1] << "," << posterior_point1[2] << ")";
        qDebug() << "Point 2: (" << posterior_point2[0] << "," << posterior_point2[1] << "," << posterior_point2[2] << ")";

        qDebug() << "Anterior Plane:";
        qDebug() << "Origin: (" << ant_origin[0] << "," << ant_origin[1] << "," << ant_origin[2] << ")";
        qDebug() << "Point 1: (" << ant_point1[0] << "," << ant_point1[1] << "," << ant_point1[2] << ")";
        qDebug() << "Point 2: (" << ant_point2[0] << "," << ant_point2[1] << "," << ant_point2[2] << ")";

        qDebug() << "Anterior Distal Chamfer Plane:";
        qDebug() << "Origin: (" << antDistalChamfer_origin[0] << "," << antDistalChamfer_origin[1] << "," << antDistalChamfer_origin[2] << ")";
        qDebug() << "Point 1: (" << antDistalChamfer_point1[0] << "," << antDistalChamfer_point1[1] << "," << antDistalChamfer_point1[2] << ")";
        qDebug() << "Point 2: (" << antDistalChamfer_point2[0] << "," << antDistalChamfer_point2[1] << "," << antDistalChamfer_point2[2] << ")";

        qDebug() << "Anterior Posterior Chamfer Plane:";
        qDebug() << "Origin: (" << antPosChamfer_origin[0] << "," << antPosChamfer_origin[1] << "," << antPosChamfer_origin[2] << ")";
        qDebug() << "Point 1: (" << antPosChamfer_point1[0] << "," << antPosChamfer_point1[1] << "," << antPosChamfer_point1[2] << ")";
        qDebug() << "Point 2: (" << antPosChamfer_point2[0] << "," << antPosChamfer_point2[1] << "," << antPosChamfer_point2[2] << ")";
        qDebug() << "========================================";
    }

    void save_plane_data_tibia(const double tibiaOrigin[3], const double tibiaPoint1[3], const double tibiaPoint2[3]) {
        for (int i = 0; i < 3; ++i) {
            tibia_origin[i] = tibiaOrigin[i];
            tibia_point1[i] = tibiaPoint1[i];
            tibia_point2[i] = tibiaPoint2[i];
        }


        qDebug() << "=== Tibia Plane Data Saved in CommonStorage ===";
        qDebug() << "Tibia Plane:";
        qDebug() << "Origin: (" << tibia_origin[0] << "," << tibia_origin[1] << "," << tibia_origin[2] << ")";
        qDebug() << "Point 1: (" << tibia_point1[0] << "," << tibia_point1[1] << "," << tibia_point1[2] << ")";
        qDebug() << "Point 2: (" << tibia_point2[0] << "," << tibia_point2[1] << "," << tibia_point2[2] << ")";


    }



    void get_plane_data(double distalOrigin[3], double distalPoint1[3], double distalPoint2[3], double posteriorOrigin[3], double posteriorPoint1[3], double posteriorPoint2[3] , double tibiaOrigin[3], double tibiaPoint1[3], double tibiaPoint2[3],
    double AntOrigin[3], double AntPoint1[3], double AntPoint2[3],
    double AntDisChamferOrigin[3], double AntDisChamferPoint1[3],double AntDisChamferPoint2[3],
    double AntPosChamferOrigin[3], double AntPosChamferPoint1[3],double AntPosChamferPoint2[3]) const {

        for (int i = 0; i < 3; ++i) {
            distalOrigin[i] = distal_origin[i];
            distalPoint1[i] = distal_point1[i];
            distalPoint2[i] = distal_point2[i];
            posteriorOrigin[i] = posterior_origin[i];
            posteriorPoint1[i] = posterior_point1[i];
            posteriorPoint2[i] = posterior_point2[i];
            tibiaOrigin[i] = tibia_origin[i];
            tibiaPoint1[i] = tibia_point1[i];
            tibiaPoint2[i] = tibia_point2[i];

            //new planes

            AntOrigin[i] = ant_origin[i];
            AntPoint1[i] = ant_point1[i];
            AntPoint2[i] = ant_point2[i];

            AntDisChamferOrigin[i] = antDistalChamfer_origin[i];
            AntDisChamferPoint1[i] = antDistalChamfer_point1[i];
            AntDisChamferPoint2[i] = antDistalChamfer_point2[i];


            AntPosChamferOrigin[i] = antPosChamfer_origin[i];
            AntPosChamferPoint1[i] = antPosChamfer_point1[i];
            AntPosChamferPoint2[i] = antPosChamfer_point2[i];

        }

        //               qDebug() << "=== Plane Data Extracted from CommonStorage ===";
        //                      qDebug() << "Distal Plane:";
        //                      qDebug() << "Origin: (" << distal_origin[0] << "," << distal_origin[1] << "," << distal_origin[2] << ")";
        //                      qDebug() << "Point 1: (" << distal_point1[0] << "," << distal_point1[1] << "," << distal_point1[2] << ")";
        //                      qDebug() << "Point 2: (" << distal_point2[0] << "," << distal_point2[1] << "," << distal_point2[2] << ")";

        //                      qDebug() << "Posterior Plane:";
        //                      qDebug() << "Origin: (" << posterior_origin[0] << "," << posterior_origin[1] << "," << posterior_origin[2] << ")";
        //                      qDebug() << "Point 1: (" << posterior_point1[0] << "," << posterior_point1[1] << "," << posterior_point1[2] << ")";
        //                      qDebug() << "Point 2: (" << posterior_point2[0] << "," << posterior_point2[1] << "," << posterior_point2[2] << ")";
        //                      qDebug() << "========================================";
    }



    //athiyaman???
    // Native deformity
    //           void getValues_native_deformity(double& valA, double& valB) const {
    //               valA = a;
    //               valB = b;
    //           }

    //           // Corrected deformity
    //           void getValues_corrected_deformity(double& valC, double& valD) const {
    //               valC = c;
    //               valD = d;
    //           }

    //           // Extension laxity (pre-op)
    //           void getValues_extension_laxity(double& valG, double& valH) const {
    //               valG = g;
    //               valH = h;
    //           }

    //           // Flexion laxity (pre-op)
    //           void getValues_flexion_laxity(double& valE, double& valF) const {
    //               valE = e;
    //               valF = f;
    //           }

    //           // Extension laxity (final gap)
    //           void getValues_extension_laxity_finalgap(double& valK, double& valL) const {
    //               valK = k;
    //               valL = l;
    //           }

    //           // Flexion laxity (final gap)
    //           void getValues_flexion_laxity_finalgap(double& valE, double& valF) const {
    //               valE = i;
    //               valF = j;
    //           }

    //           //added by athiyaman - 18/07/25
    //           void getValues_resection_depth_femur(double& medDist, double& latDist, double& medPost, double& latPost) const {
    //               medDist = femur_medial_distal;
    //               latDist = femur_lateral_distal;
    //               medPost = femur_medial_posterior;
    //               latPost = femur_lateral_posterior;
    //           }

    QString CommonStorage::get_Gender() const {
        return m_gender;
    }

    void CommonStorage::set_Gender(const QString& gender) {
        m_gender = gender;
    }









private:
    CommonStorage() {}
    CommonStorage(const CommonStorage&) = delete;
    CommonStorage& operator=(const CommonStorage&) = delete;

    double a = 0.0, b = 0.0, c = 0.0, d = 0.0, e = 0.0 , f = 0.0 , g =0.0 , h = 0.0 , i=0.0 , j=0.0 , k=0.0 ,l=0.0 ,m=0.0 ,n=0.0,o=0.0,p=0.0,q=0.0,r=0.0,s=0.0,t=0.0,u=0.0,v=0.0 ;
    QString w , x ,y , z;
    double final_landmarks[16][3] = {};
    double flexed_femur_landmarks[16][3] = {};

    double patient_ID;   //added by athiyaman - 18/07/25


    // Plane data storage
    double distal_origin[3] = {};
    double distal_point1[3] = {};
    double distal_point2[3] = {};
    double posterior_origin[3] = {};
    double posterior_point1[3] = {};
    double posterior_point2[3] = {};

    double ant_origin[3] = {};
    double ant_point1[3] = {};
    double ant_point2[3] = {};

    double antDistalChamfer_origin[3] = {};
    double antDistalChamfer_point1[3] = {};
    double antDistalChamfer_point2[3] = {};

    double antPosChamfer_origin[3] = {};
    double antPosChamfer_point1[3] = {};
    double antPosChamfer_point2[3] = {};



    double tibia_origin[3] = {};
    double tibia_point1[3] = {};
    double tibia_point2[3] = {};



    double femur_medial_distal = 0.0;
    double femur_lateral_distal = 0.0;
    double femur_medial_posterior = 0.0;
    double femur_lateral_posterior = 0.0;

    double tibia_medial = 0.0;
    double tibia_lateral = 0.0;
    QString m_gender;


};

#endif // COMMONSTORAGE_H
