/*
 *  OgrePlugin_GucefParticleFX: GUCEF particle affectors and renderers for Ogre's ParticleFX
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "OgreVector3.h"
#include "OgreQuaternion.h"
#include "OgreString.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H
#include "OgrePlugin_GucefParticleFX_ogreline.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/


/** How a mesh particle is turned: along its own axes, the velocity, to the camera position or parallel to the camera plane */
enum EMeshParticleFacing
{
    MESHFACING_DEFAULT = 0,
    MESHFACING_VELOCITY,
    MESHFACING_CAMERA_POSITION,
    MESHFACING_CAMERA_PLANE
};

/** The order of the rotations about the three axes, first applied first */
enum EMeshParticleEulerOrder
{
    MESHEULER_XYZ = 0,
    MESHEULER_XZY,
    MESHEULER_YXZ,
    MESHEULER_YZX,
    MESHEULER_ZXY,
    MESHEULER_ZYX
};

enum EMeshParticleSort
{
    MESHSORT_NONE = 0,
    MESHSORT_VIEW_DEPTH,        /**< back to front */
    MESHSORT_AGE_ASCENDING,     /**< youngest first */
    MESHSORT_AGE_DESCENDING     /**< oldest first */
};

/** One mesh a particle can show */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP SMeshParticleEntry
{
    public:
    Ogre::String mesh;
    float weight;
    Ogre::Vector3 scale;            /**< of the vertices, before the rotation */
    Ogre::Quaternion rotation;      /**< of the vertices, after the scale */
    Ogre::Vector3 pivot;            /**< added after the rotation, in mesh units */
    GUCEF::vector< Ogre::String > materials;  /**< one per submesh of the mesh; an empty name keeps what the settings or the mesh say */

    SMeshParticleEntry( void );

    /** Reads "<file> [<weight>] [scale x y z] [rotation w x y z] [pivot x y z] [materials <m0> <m1> ...]"; false when it does not parse */
    bool Parse( const Ogre::String& value );
};

/** What the script of the renderer sets: everything that does not change per particle */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP SMeshParticleSettings
{
    public:
    float referenceSize;                        /**< D: twice the largest distance from the origin of a mesh after its entry transform and the largest random scale */
    GUCEF::vector< SMeshParticleEntry > entries;
    GUCEF::vector< Ogre::String > overrideMaterials;      /**< one per submesh; an empty name keeps the material of the mesh; none: the material of the system for all */
    EMeshParticleFacing facing;
    Ogre::Vector3 facingAxis;                   /**< the mesh axis that follows the facing direction */
    Ogre::Vector3 upAxis;                       /**< the mesh axis that is turned to the locked axis */
    bool lockedAxisEnabled;
    Ogre::Vector3 lockedAxis;
    bool lockedAxisWorld;
    Ogre::Vector3 scaleMin;
    Ogre::Vector3 scaleMax;
    bool scaleUniform;
    Ogre::Vector3 startRotationMin;             /**< degrees */
    Ogre::Vector3 startRotationMax;
    Ogre::Vector3 rotationRateMin;              /**< degrees per second */
    Ogre::Vector3 rotationRateMax;
    EMeshParticleEulerOrder rotationOrder;
    unsigned int subUvColumns;
    unsigned int subUvRows;
    bool subUvBlend;
    float subUvFramesPerLife;                   /**< 0: the frame is the texture coordinate index of the particle */
    float subUvStart;                           /**< the first frame of the animation */
    unsigned int subUvFrameCount;               /**< the frames the animation loops over; 0: all of the sheet */
    EMeshParticleSort sort;
    float maxCameraDistance;                    /**< 0: off */
    float minCameraDistance;
    unsigned int lodLevel;

    SMeshParticleSettings( void );

    /** The first free texture coordinate set 't' needs t+4 (t+5 with blend) <= 7 */
    unsigned int GetInstanceTexCoordCount( void ) const;
};

/** What a particle contributes to its transform */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP SMeshParticleInput
{
    public:
    Ogre::Vector3 position;
    Ogre::Vector3 direction;
    float width;                                /**< the size of the particle in metres */
    float age;                                  /**< seconds */
    float totalLife;                            /**< seconds */
    unsigned int texcoordIndex;
    Ogre::Vector3 cameraPosition;               /**< in the space of the particle position */
    Ogre::Vector3 cameraForward;
    float entryRandom;                          /**< 0..1 each */
    float scaleRandom[ 3 ];                     /**< [ 0 ] is the one of a uniform scale */
    float startRotationRandom[ 3 ];
    float rotationRateRandom[ 3 ];

    SMeshParticleInput( void );

    /** Fills the random values from the identity of a particle: the same values for its whole life */
    void SetRandomsOf( const void* particle );
};

/** The values the shader reads per instance. A struct as it is a memory layout */
struct GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP SMeshParticleResult
{
    float rows[ 12 ];                           /**< the three rows of the 3 x 4 matrix, row major */
    float uvRect[ 4 ];                          /**< u0 v0 du dv of the frame */
    float blend[ 4 ];                           /**< u0 v0 of the next frame, the blend fraction, 0 */
    unsigned int entry;
    bool isMirrored;                            /**< the matrix turns the triangles inside out */

    SMeshParticleResult( void );
};

/**
 *  The transform of a mesh particle, as pure math without a scene:
 *
 *    E  = start rotation + rotation rate * age, per axis in degrees, each between the min and max by the random value
 *    Qp = the rotation about the three fixed axes of the particle frame in the order of the settings, the first axis
 *         first: Q = R(last) * R(middle) * R(first) (the convention of Unity's Quaternion.Euler for ZXY)
 *    Qf = the facing rotation: the shortest arc from the facing axis to the facing direction; with a locked axis the
 *         direction is first projected on the plane normal to the axis and the rotation also takes the up axis to it
 *    s  = width / referenceSize * the random scale per axis
 *    v' = position + Qf * Qp * ( s * ( Qe * ( entryScale * v ) + entryPivot ) )
 */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP CMeshParticleTransform
{
    public:

    /** The entry a particle shows, from the cumulative normalised weights and a random value 0..1 */
    static unsigned int ChooseEntry( const SMeshParticleSettings& settings, float random );

    /** Q = R(last) * R(middle) * R(first) of the angles in degrees per axis */
    static Ogre::Quaternion GetEulerRotation( const Ogre::Vector3& degrees, EMeshParticleEulerOrder order );

    static Ogre::Quaternion GetFacingRotation( const SMeshParticleSettings& settings, const SMeshParticleInput& input );

    /** The frame of a particle: the index in the sheet and the fraction towards the next frame, and the frame after it (which wraps with the animation) */
    static void GetFrame( const SMeshParticleSettings& settings, const SMeshParticleInput& input, unsigned int& frame, float& fraction, unsigned int& nextFrame );

    static void Compute( const SMeshParticleSettings& settings, const SMeshParticleInput& input, SMeshParticleResult& result );

    private:

    CMeshParticleTransform( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H ? */
