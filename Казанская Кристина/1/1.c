#include <stdio.h>
#include <math.h>

int main() {
    double h_cm, w_cm, d_cm;
    double rhoDSP, rhoDVP, rhoWood;

    scanf("%lf %lf %lf", &h_cm, &w_cm, &d_cm);
    scanf("%lf %lf %lf", &rhoDSP, &rhoDVP, &rhoWood);

    const double CM = 0.01;
    const double tDVP = 0.005;
    const double tDSP = 0.015;
    const double tWood = 0.01;
    const double shelfStep = 0.40;

    double h = h_cm * CM;
    double w = w_cm * CM;
    double d = d_cm * CM;

    int shelves = (int)floor((h - 1e-9) / shelfStep);
    if (shelves < 0) shelves = 0;

    double mBack = rhoDVP * h * w * tDVP;
    double mSides = rhoDSP * 2.0 * h * d * tDSP;
    double mTopBottom = rhoDSP * 2.0 * w * d * tDSP;
    double mDoors = rhoWood * h * w * tWood;

    double shelfWidth = w - 2.0 * tDSP;
    if (shelfWidth < 0.0) shelfWidth = 0.0;

    double mShelves = rhoDSP * shelves * shelfWidth * d * tDSP;

    double totalMass = mBack + mSides + mTopBottom + mDoors + mShelves;

    printf("%.6f\n", totalMass);

    return 0;
}