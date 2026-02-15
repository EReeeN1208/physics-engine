//
// Created by erenk on 2/15/2026.
//

#include "scenario_util.h"

#include "rlgl.h"


Matrix MatToRl(const glm::mat4 &m) {
    Matrix r;

    r.m0  = m[0][0]; r.m4  = m[1][0]; r.m8  = m[2][0]; r.m12 = m[3][0];
    r.m1  = m[0][1]; r.m5  = m[1][1]; r.m9  = m[2][1]; r.m13 = m[3][1];
    r.m2  = m[0][2]; r.m6  = m[1][2]; r.m10 = m[2][2]; r.m14 = m[3][2];
    r.m3  = m[0][3]; r.m7  = m[1][3]; r.m11 = m[2][3]; r.m15 = m[3][3];

    return r;
}

Vector3 Vec3ToRL(const glm::vec3 &v) {
    return {v.x, v.y, v.z};
}

void drawArrow(vec3 origin, vec3 arrowVector, float lengthCoefficient, Color arrowColor) {


    //    arrowVector *= lengthCoefficient;
    arrowVector *= lengthCoefficient;


    vec3 norm = glm::normalize(arrowVector);

    arrowVector += origin;

    vec3 arrowHeadStart = arrowVector - 0.5f * norm;
    //arrowHeadStart *= lengthCoefficient;

    float rSmall = 0.09 * sqrtf(lengthCoefficient);
    rSmall < 0.06 ? rSmall = 0.06 : rSmall;


    DrawCylinderEx(Vec3ToRL(arrowHeadStart), Vec3ToRL(arrowVector), 0.2, rSmall, 12, arrowColor);
    arrowColor.a *= 0.6;
    DrawCylinderEx(Vec3ToRL(origin), Vec3ToRL(arrowVector), rSmall, rSmall, 12, arrowColor);

}

void drawSpring(vec3 start, vec3 end, float radius, float restLength) {
    Color springColor = RED;

    int subdivisions = restLength / 1;

    subdivisions < 5 ? subdivisions = 5 : subdivisions;

    glm::vec3 direction = end - start;
    float totalLength = glm::length(direction);
    if (totalLength <= 0.0f) return;

    glm::vec3 dirNorm = direction / totalLength;
    float segmentLength = totalLength / subdivisions;

    for (int i = 0; i < subdivisions; ++i) {
        // draw only even segments (filled / blank alternating)
        if (i % 2 != 0) continue;

        glm::vec3 segStart = start + dirNorm * (segmentLength * i);
        glm::vec3 segEnd   = start + dirNorm * (segmentLength * (i + 1));

        DrawCylinderEx(Vec3ToRL(segStart),Vec3ToRL(segEnd),radius,radius,12,springColor
        );
    }

    springColor.a *= 0.4;

    DrawCylinderEx(Vec3ToRL(start), Vec3ToRL(end), radius/2, radius/2, 12, springColor);

}

void drawBodyArrows(physics_engine::RigidBody &body, float lengthCoefficient) {

    for (const auto forceComponent : body.forceComponents) {
        drawArrow(forceComponent.forceWorldPoint, forceComponent.forceComponent, lengthCoefficient, ORANGE);
    }

    drawArrow(body.netForce.forceWorldPoint, body.netForce.forceComponent, lengthCoefficient, GREEN);
}

void drawGridCustom(int slices, float spacing, char axis, float alpha) {
    int halfSlices = slices/2;

    rlBegin(RL_LINES);
    for (int i = -halfSlices; i <= halfSlices; i++)
    {
        if (i == 0)
        {
            rlColor4f(0.5f, 0.5f, 0.5f, alpha);
        }
        else
        {
            rlColor4f(0.75f, 0.75f, 0.75f, alpha);
        }

        switch (axis) {
            default: {
                rlVertex3f(0.0f, (float)i*spacing, (float)-halfSlices*spacing);
                rlVertex3f(0.0f, (float)i*spacing, (float)halfSlices*spacing);

                rlVertex3f(0.0f, (float)-halfSlices*spacing, (float)i*spacing);
                rlVertex3f( 0.0f, (float)halfSlices*spacing,(float)i*spacing);

                rlVertex3f((float)i*spacing, 0.0f, (float)-halfSlices*spacing);
                rlVertex3f((float)i*spacing, 0.0f, (float)halfSlices*spacing);

                rlVertex3f((float)-halfSlices*spacing, 0.0f, (float)i*spacing);
                rlVertex3f((float)halfSlices*spacing, 0.0f, (float)i*spacing);

                rlVertex3f((float)i*spacing, (float)-halfSlices*spacing, 0.0f);
                rlVertex3f((float)i*spacing, (float)halfSlices*spacing, 0.0f);

                rlVertex3f((float)-halfSlices*spacing, (float)i*spacing, 0.0f);
                rlVertex3f((float)halfSlices*spacing,  (float)i*spacing, 0.0f);

                break;
            }
            case 'x': {
                rlVertex3f(0.0f, (float)i*spacing, (float)-halfSlices*spacing);
                rlVertex3f(0.0f, (float)i*spacing, (float)halfSlices*spacing);

                rlVertex3f(0.0f, (float)-halfSlices*spacing, (float)i*spacing);
                rlVertex3f( 0.0f, (float)halfSlices*spacing,(float)i*spacing);
                break;
            }
            case 'y': {
                rlVertex3f((float)i*spacing, 0.0f, (float)-halfSlices*spacing);
                rlVertex3f((float)i*spacing, 0.0f, (float)halfSlices*spacing);

                rlVertex3f((float)-halfSlices*spacing, 0.0f, (float)i*spacing);
                rlVertex3f((float)halfSlices*spacing, 0.0f, (float)i*spacing);
                break;
            }
            case 'z': {
                rlVertex3f((float)i*spacing, (float)-halfSlices*spacing, 0.0f);
                rlVertex3f((float)i*spacing, (float)halfSlices*spacing, 0.0f);

                rlVertex3f((float)-halfSlices*spacing, (float)i*spacing, 0.0f);
                rlVertex3f((float)halfSlices*spacing,  (float)i*spacing, 0.0f);
                break;
            }
        }
    }
    rlEnd();
}