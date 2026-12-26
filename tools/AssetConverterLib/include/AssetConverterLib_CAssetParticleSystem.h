/*
 *  AssetConverterLib: an engine-neutral particle system of the intermediate model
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

#ifndef ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H
#define ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPARTICLECURVE_H
#include "AssetConverterLib_CAssetParticleCurve.h"
#define ASSETCONVERTERLIB_CASSETPARTICLECURVE_H
#endif /* ASSETCONVERTERLIB_CASSETPARTICLECURVE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPARTICLEGRADIENT_H
#include "AssetConverterLib_CAssetParticleGradient.h"
#define ASSETCONVERTERLIB_CASSETPARTICLEGRADIENT_H
#endif /* ASSETCONVERTERLIB_CASSETPARTICLEGRADIENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A particle system in engine-neutral terms, attached to a node of the scene
 *  (CAssetNode::particleSystem) and written to the "particles" list of the sidecar.
 *
 *  Conventions after the normalisation: metres, seconds, +Y up, right handed, angles in degrees; vectors in the space of
 *  the node of the system; gravity and forces in the simulation space; colours as authored. Curves over the lifetime
 *  use the normalised age of a particle (0..1), the emission curves the normalised time of the cycle. The materials and
 *  the mesh of the renderer are indices into the lists of the scene (-1 for none). A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetParticleSystem
{
    public:

    class ASSETCONVERTERLIB_PUBLIC_CPP SBurst
    {
        public:

        Float32 time;                   /**< seconds into the cycle */
        CAssetParticleCurve count;
        UInt32 cycles;                  /**< 0: repeats for ever */
        Float32 interval;               /**< seconds between the cycles of the burst */
        Float32 probability;

        SBurst( void );
    };
    typedef GUCEF::vector< SBurst > TBurstVector;

    class ASSETCONVERTERLIB_PUBLIC_CPP SShape
    {
        public:

        TParticleShape type;
        Float32 position[ 3 ];
        Float32 rotation[ 4 ];          /**< quaternion x, y, z, w: turns the canonical shape (axis +Y) into place */
        Float32 scale[ 3 ];
        Float32 radius;
        Float32 radiusThickness;        /**< 0: the surface, 1: the whole volume */
        Float32 angle;                  /**< half angle of a cone */
        Float32 arc;                    /**< of a circle, cone or ring */
        Float32 length;                 /**< of a cone */
        Float32 boxSize[ 3 ];           /**< full sizes of a box (and the bounds of a mesh shape) */
        Float32 ringRadius;             /**< the tube radius of a ring */
        Float32 ringHeight;
        Float32 ringInnerRadius;
        Int32 mesh;                     /**< of a mesh shape */
        TParticleDirectionMode directionMode;
        Float32 direction[ 3 ];         /**< of fixed emission, normalised */
        Float32 spreadAngle;            /**< half angle around the direction */
        Float32 randomDirectionAmount;  /**< 0..1 towards a random direction */

        SShape( void );

        /** The axis of the shape: +Y turned by the rotation */
        void GetAxis( Float32 axis[ 3 ] ) const;
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SVectorCurves
    {
        public:

        bool enabled;
        CAssetParticleCurve x;
        CAssetParticleCurve y;
        CAssetParticleCurve z;
        TParticleSpace space;

        SVectorCurves( void );

        /** Whether all three are constant (also when not enabled) */
        bool IsConstant( void ) const;

        void GetAverage( Float32 out[ 3 ] ) const;
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SNoise
    {
        public:

        bool enabled;
        CAssetParticleCurve strength;
        Float32 frequency;
        Float32 scrollSpeed;
        UInt32 octaves;

        SNoise( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SPlane
    {
        public:

        Float32 point[ 3 ];
        Float32 normal[ 3 ];

        SPlane( void );
    };
    typedef GUCEF::vector< SPlane > TPlaneVector;

    class ASSETCONVERTERLIB_PUBLIC_CPP SCollision
    {
        public:

        bool enabled;
        bool world;                     /**< collides with the scene, not with planes */
        TPlaneVector planes;
        Float32 bounce;
        Float32 dampen;
        Float32 lifetimeLoss;

        SCollision( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP STextureSheet
    {
        public:

        bool enabled;
        UInt32 tilesX;
        UInt32 tilesY;
        bool singleRow;
        Int32 rowIndex;                 /**< -1: a random row */
        CAssetParticleCurve frameOverTime;  /**< 0..1 over the frames of a cycle */
        CAssetParticleCurve startFrame;     /**< 0..1 */
        Float32 cycles;                 /**< per lifetime */
        Float32 fps;                    /**< frames per second when animated by time, 0 when by lifetime */

        STextureSheet( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SRenderer
    {
        public:

        TParticleRenderMode mode;
        TParticleAlignment alignment;
        Int32 material;
        Int32 trailMaterial;
        Int32 mesh;
        Float32 quadSize[ 2 ];
        Float32 pivot[ 3 ];             /**< offset of the quad in its own sizes */
        Float32 lengthScale;
        Float32 velocityScale;
        TParticleBlendMode blendMode;
        Float32 alphaCutoff;            /**< 0 for none */
        Float32 tint[ 4 ];
        bool useParticleColour;
        bool lit;
        bool softParticles;
        TParticleSortMode sortMode;
        Float32 lightRadius;            /**< PARTICLERENDER_LIGHT: how far the light of a particle reaches */

        SRenderer( void );
    };

    /** One mesh a mesh particle can show; the entry is chosen per particle by the weights */
    class ASSETCONVERTERLIB_PUBLIC_CPP SMeshEntry
    {
        public:

        Int32 mesh;                     /**< index into the meshes of the scene, -1 for none */
        Float32 weight;                 /**< relative chance of the entry */
        Float32 scale[ 3 ];             /**< of the mesh vertices, before the rotation; a negative value mirrors */
        Float32 rotation[ 4 ];          /**< quaternion x, y, z, w, applied to the mesh vertices after the scale */
        Float32 pivot[ 3 ];             /**< added to the vertices after the rotation, in the units of the mesh */
        SMeshEntry( void );
    };
    typedef GUCEF::vector< SMeshEntry > TMeshEntryVector;
    /** The settings of the mesh particles of a PARTICLERENDER_MESH renderer */
    class ASSETCONVERTERLIB_PUBLIC_CPP SMeshParticles
    {
        public:

        TMeshEntryVector meshes;        /**< renderer.mesh stays the mesh of the first entry for readers of the single mesh field */
        GUCEF::vector< Int32 > overrideMaterials;   /**< material per submesh, -1: the material of the mesh; empty: renderer.material for all, or those of the mesh */
        TParticleMeshFacing facing;
        Float32 facingAxis[ 3 ];        /**< the mesh axis that follows the facing direction; +X */
        Float32 upAxis[ 3 ];            /**< the mesh axis that is turned to the locked axis; +Y */
        bool lockedAxisEnabled;
        Float32 lockedAxis[ 3 ];
        TParticleSpace lockedAxisSpace;
        bool subUvBlend;               /**< blends between the frames of the texture sheet */
        Float32 minCameraDistance;      /**< 0: no limit */
        Float32 maxCameraDistance;      /**< 0: no limit */
        UInt32 lodLevel;
        Float32 scaleMin[ 3 ];          /**< random scale per particle: the range of the factor of the three axes */
        Float32 scaleMax[ 3 ];
        bool scaleUniform;              /**< one random factor for the three axes */
        SMeshParticles( void );
    };
    class ASSETCONVERTERLIB_PUBLIC_CPP SSubEmitter
    {
        public:

        Int32 system;                   /**< index into the particle systems of the scene */
        TParticleTrigger trigger;
        Float32 probability;
        UInt32 inherit;                 /**< flags of the source */

        SSubEmitter( void );
    };
    typedef GUCEF::vector< SSubEmitter > TSubEmitterVector;

    class ASSETCONVERTERLIB_PUBLIC_CPP STrails
    {
        public:

        bool enabled;
        CAssetParticleCurve lifetime;
        CAssetParticleCurve widthOverTrail;
        CAssetParticleGradient colourOverTrail;
        Float32 minVertexDistance;
        bool worldSpace;
        bool inheritColour;

        STrails( void );
    };

    CORE::CString name;

    // main
    Float32 duration;
    bool looping;
    bool playOnAwake;               /**< emits from the start; false: a script starts it */
    Float32 prewarm;
    CAssetParticleCurve startDelay;
    Float32 simulationSpeed;
    TParticleSpace simulationSpace;
    UInt32 maxParticles;
    bool hasBounds;
    Float32 boundsMin[ 3 ];
    Float32 boundsMax[ 3 ];

    // emission
    CAssetParticleCurve rateOverTime;
    CAssetParticleCurve rateOverDistance;
    TBurstVector bursts;
    Float32 explosiveness;
    Float32 emissionRandomness;

    // start values
    CAssetParticleCurve startLifetime;
    CAssetParticleCurve startSpeed;
    CAssetParticleCurve startSize;
    bool startSize3D;
    CAssetParticleCurve startSizeY;
    CAssetParticleCurve startSizeZ;
    CAssetParticleCurve startRotation;      /**< degrees; about Z when startRotation3D */
    bool startRotation3D;
    CAssetParticleCurve startRotationX;     /**< degrees, only read when startRotation3D */
    CAssetParticleCurve startRotationY;
    CAssetParticleGradient startColour;

    SShape shape;

    // over lifetime
    SVectorCurves velocity;
    CAssetParticleCurve speedModifier;
    SVectorCurves force;
    Float32 gravity[ 3 ];
    CAssetParticleCurve linearAcceleration;
    CAssetParticleCurve radialAcceleration;
    CAssetParticleCurve tangentialAcceleration;
    /**
     *  The orbit over the lifetime moves positions, not velocities: radians per second about the axes of the system
     *  (x, y and z), around the origin of the system plus orbitalOffset; radialVelocity: units per second away from
     *  that centre (negative: towards it). Not enabled: no orbit and no radial motion.
     */
    SVectorCurves orbitalVelocity;
    Float32 orbitalOffset[ 3 ];
    CAssetParticleCurve radialVelocity;
    CAssetParticleCurve damping;
    bool limitSpeed;
    CAssetParticleCurve speedLimit;
    Float32 speedLimitDampen;
    CAssetParticleCurve drag;
    Float32 quadraticDrag;          /**< the drag by the square of the speed: dv/dt = -quadraticDrag * |v| * v, per unit of length */
    Float32 windVelocity[ 3 ];      /**< the velocity of the wind in the simulation space */
    Float32 windResponse;           /**< how fast a velocity moves to the wind: by 1 - exp( -windResponse * dt ), per second; 0: no wind */
    bool sizeOverLifetimeEnabled;
    CAssetParticleCurve sizeOverLifetime;
    bool sizeOverLifetimeSeparate;
    CAssetParticleCurve sizeOverLifetimeY;
    CAssetParticleCurve sizeOverLifetimeZ;
    CAssetParticleCurve angularVelocity;    /**< degrees per second; about Z when angularVelocity3D */
    bool angularVelocity3D;
    CAssetParticleCurve angularVelocityX;
    CAssetParticleCurve angularVelocityY;
    TParticleEulerOrder rotationOrder;      /**< the order of the start rotation and rotation over time of the three axes; ZXY */
    bool colourOverLifetimeEnabled;
    CAssetParticleGradient colourOverLifetime;
    bool alphaOverLifetimeEnabled;
    CAssetParticleCurve alphaOverLifetime;
    bool emissionOverLifetimeEnabled;
    CAssetParticleCurve emissionOverLifetime;

    SNoise noise;
    SCollision collision;
    STextureSheet textureSheet;
    SRenderer renderer;
    SMeshParticles meshParticles;           /**< used by PARTICLERENDER_MESH */
    TSubEmitterVector subEmitters;
    STrails trails;

    /** the source properties as read: lossless provenance for a later mapping */
    CORE::CDataNode source;

    CAssetParticleSystem( void );

    /**
     *  Converts the vectors, the shape and the distances by the signed axis permutation 'p' (3 x 3, column major) and
     *  the unit scale of the normalisation; 'determinant' is -1 for a mirror. The canonical shape axis stays +Y.
     */
    void ConvertSpace( const Float32 p[ 9 ], Float32 scale, Float32 determinant );

    /** Whether one of the systems of the scene starts this one as a sub-emitter */
    static bool IsSubEmitter( const GUCEF::vector< CAssetParticleSystem >& systems, UInt32 index );

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H ? */
