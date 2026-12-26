/*
 *  gucefMATERIAL: the look of a scene as the cooker stores it (.guplook): exposure, tonemapping, fog, sky, clouds and volumes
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

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_MATERIAL_CLOOKSETTINGS_H
#include "gucefMATERIAL_CLookSettings.h"
#define GUCEF_MATERIAL_CLOOKSETTINGS_H
#endif /* GUCEF_MATERIAL_CLOOKSETTINGS_H ? */

#ifndef GUCEF_MATERIAL_CSCREENSPACESETTINGS_H
#include "gucefMATERIAL_CScreenSpaceSettings.h"
#define GUCEF_MATERIAL_CSCREENSPACESETTINGS_H
#endif /* GUCEF_MATERIAL_CSCREENSPACESETTINGS_H ? */

#ifndef GUCEF_MATERIAL_CVOLUMETRICFOGSETTINGS_H
#include "gucefMATERIAL_CVolumetricFogSettings.h"
#define GUCEF_MATERIAL_CVOLUMETRICFOGSETTINGS_H
#endif /* GUCEF_MATERIAL_CVOLUMETRICFOGSETTINGS_H ? */

#ifndef GUCEF_MATERIAL_MACROS_H
#include "gucefMATERIAL_macros.h"
#define GUCEF_MATERIAL_MACROS_H
#endif /* GUCEF_MATERIAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The look of a scene: the lighting units, the look settings (exposure, tonemapping, grading, bloom, vignette), the fog,
 *  the sky with its clouds, the ambient light, the sun and the volumes that override the look inside their bounds. The
 *  cooker writes it next to the scene as "<scene>.guplook.<codec>" (the codec is the last extension: Load() and Save()
 *  choose the data store codec from it, so a text and a binary data node file both work) and names it in the
 *  scene userData "sceneLook". Lengths are metres and densities are per metre along the up axis of the scene, colours
 *  are linear; a physical scene has lights in candela and lux, emissive light in nits and an exposure. This class holds
 *  data and blends it for a camera position; the drawing is CSceneLook.
 *
 *  The data tree has the attributes "format" and "version", "lightingUnits", "indirectLighting" and "sun" (the name of the sun node), and
 *  the children "look" (CLookSettings), "fog", "sky" (with "clouds"), "ambient" ("colour", "fromSky") and "volumes",
 *  a list of volumes with "node", "shape" ("box" or "sphere"), "extents", "blend" (the blend distance), "priority",
 *  "weight" and "look". The names of the members are those of the structures below. Vectors are lists of numbers (or a
 *  text with blanks between the numbers). Enumerations are written as names and read as names or numbers.
 *
 *  Blend() weighs a volume by its weight times a linear fall off over its blend distance outside its bounds.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CSceneLookDefinition : public CORE::CIDataNodeSerializable
{
    public:

    static const char* const FormatName;        /**< "guplook" */
    static const UInt32 FormatVersion = 1;
    static const char* const FileExtension;     /**< "guplook": the first of the two extensions, the codec is the second */

    enum EFogMode
    {
        FOGMODE_NONE = 0,
        FOGMODE_EXP     ,
        FOGMODE_EXP2    ,
        FOGMODE_LINEAR
    };

    /** Where the light that the surfaces of the scene throw on each other comes from */
    enum EIndirectLighting
    {
        INDIRECTLIGHTING_AUTOMATIC = 0,         /**< the baked light of the scene, else what the render system can do */
        INDIRECTLIGHTING_BAKED        ,         /**< the baked light or none */
        INDIRECTLIGHTING_VOXEL        ,         /**< cones through a grid of voxels */
        INDIRECTLIGHTING_FIELD        ,         /**< a field of probes that follow the lights */
        INDIRECTLIGHTING_NONE
    };

    enum ECloudKind
    {
        CLOUDS_NONE = 0,
        CLOUDS_VOLUMETRIC,
        CLOUDS_LAYER2D
    };

    /** The fog of the scene: exponential height fog with a second layer and an inscattering towards the sun, or the fog modes of a fixed function pipeline */
    class GUCEF_MATERIAL_PUBLIC_CPP SFog
    {
        public:

        EFogMode mode;
        Float32 colour[ 3 ];                    /**< linear; in a physical scene the inscattering luminance in nits */
        Float32 density;                        /**< per metre, natural exponent */
        Float32 start;                          /**< metres */
        Float32 end;                            /**< metres (linear) */
        Float32 height;                         /**< metres along the up axis */
        Float32 heightFalloff;                  /**< per metre, natural exponent: the density is density x e^( -heightFalloff x ( h - height ) ); 0: not height based */
        Float32 maxOpacity;                     /**< 0..1 */
        Float32 directionalInscattering[ 3 ];   /**< the inscattering towards the sun, linear; zero: none */
        Float32 directionalExponent;
        Float32 directionalStart;               /**< metres from the camera */
        Float32 secondDensity;                  /**< the second exponential layer, per metre; 0: none */
        Float32 secondHeightFalloff;            /**< per metre, natural exponent, as 'heightFalloff' */
        Float32 secondHeightOffset;             /**< metres from 'height' */
        Float32 cutoffDistance;                 /**< metres from the camera beyond which nothing is fogged (sky meshes); 0: none */
        SFog( void );
    };

    class GUCEF_MATERIAL_PUBLIC_CPP SCloudLayer
    {
        public:

        ECloudKind kind;
        Float32 bottomAltitude;                 /**< metres above the surface of the ground sphere */
        Float32 thickness;                      /**< metres */
        Float32 coverage;                       /**< 0..1 */
        Float32 density;
        Float32 shapeScale;
        Float32 erosion;                        /**< 0..1 */
        Float32 windDirection[ 2 ];
        Float32 windSpeed;                      /**< metres per second */
        Float32 albedo[ 3 ];
        Float32 opacity;                        /**< the layer variant */
        bool castsShadows;
        SCloudLayer( void );
    };

    /** The sky: the atmosphere of a ground sphere, the colours of a gradient or sphere sky, the texture of a cube or equirectangular sky, the Unity procedural sky, the sun disc and the clouds */
    class GUCEF_MATERIAL_PUBLIC_CPP SSky
    {
        public:

        CORE::CString kind;                     /**< "", "atmosphere", "cubemap", "sphere", "gradient", "equirect", "unityProcedural" or "mesh" */
        CORE::CString texture;                  /**< resource name of the cube (the base name of the six faces) or equirectangular texture; empty: none */
        Float32 intensity;
        Float32 groundSphereRadius;             /**< metres */
        Float32 atmosphereHeight;
        Float32 rayleighScattering[ 3 ];        /**< per metre */
        Float32 rayleighScaleHeight;
        Float32 mieScattering[ 3 ];
        Float32 mieAbsorption[ 3 ];
        Float32 mieScaleHeight;
        Float32 mieAnisotropy;
        Float32 ozoneAbsorption[ 3 ];
        Float32 ozoneTipAltitude;
        Float32 ozoneWidth;
        Float32 groundAlbedo[ 3 ];
        Float32 multiScattering;
        Float32 skyLuminanceFactor[ 3 ];
        Float32 aerialPerspectiveScale;
        Float32 aerialPerspectiveStart;         /**< metres */
        Float32 heightFogContribution;
        bool groundSphereTopAtOrigin;
        Float32 sunDiscAngle;                   /**< radians, the full angle */
        Float32 sunDiscLuminanceScale;
        Float32 zenithColour[ 3 ];
        Float32 horizonColour[ 3 ];
        Float32 groundColour[ 3 ];
        Float32 horizonFalloff;
        bool coloursFromSun;
        Float32 starsBrightness;
        Float32 textureRotation;                /**< radians about the up axis */
        Float32 textureIntensity;
        Float32 unityProcedural[ 6 ];           /**< sun size, sun size convergence, atmosphere thickness, exposure, sun disk mode, unused */
        Float32 unitySkyTint[ 3 ];
        Float32 unityGroundColour[ 3 ];
        Float32 sunElevation;                   /**< radians; used when the scene has no sun node */
        Float32 sunAzimuth;
        SCloudLayer clouds;
        bool ambientFromSky;
        Float32 lowerHemisphereColour[ 3 ];
        bool lowerHemisphereBlack;
        CORE::CString skyLightCubemap;          /**< resource name of the cube the sky light is made of instead of the sky as drawn (Unreal SLS_SpecifiedCubemap); empty: the sky */
        Float32 skyLightCubemapAngle;           /**< radians about the up axis, as textureRotation (Unreal SourceCubemapAngle) */
        Float32 skyLightIntensity;              /**< factor on the diffuse and the reflected sky light (Unreal SkyLight Intensity) */
        Float32 skyLightRecaptureAngle;         /**< radians the sun may move before the sky light is captured again */
        Float32 skyLightRecaptureInterval;      /**< seconds after which the sky light is captured again whatever changed; 0: only on a change */
        SSky( void );
    };

    class GUCEF_MATERIAL_PUBLIC_CPP SAmbient
    {
        public:

        bool hasAmbient;
        Float32 colour[ 3 ];                    /**< linear, the intensity applied */
        bool fromSky;                           /**< the ambient light comes from the sky as drawn */
        SAmbient( void );
    };

    /** A volume that overrides the look inside its bounds; the node is a node of the cooked scene */
    class GUCEF_MATERIAL_PUBLIC_CPP SVolume
    {
        public:

        enum EShape { SHAPE_BOX = 0, SHAPE_SPHERE };

        /**
         *  How the weight falls off between the bounds of the volume and 'blendDistance' away from them: Unreal
         *  (FSceneView::AddPostProcessingSettings) 1 - d / blendDistance; Unity Volume of the render pipelines core
         *  (VolumeManager.Update, URP and HDRP) 1 - d^2 / blendDistance^2; Unity Post Processing v2 (PostProcessManager)
         *  1 - (d / 2)^2 / blendDistance^2, so the influence reaches twice as far.
         */
        enum EFalloff { FALLOFF_LINEAR = 0, FALLOFF_QUADRATIC, FALLOFF_QUADRATIC_HALVED_DISTANCE };

        CORE::CString node;                     /**< the name of the node the volume sits on */
        EShape shape;
        Float32 extents[ 3 ];                   /**< full size along the node axes, metres; a sphere uses the first value as its diameter */
        Float32 blendDistance;                  /**< metres */
        EFalloff falloff;
        Float32 priority;
        Float32 weight;
        CLookSettings look;
        Float32 position[ 3 ];                  /**< the world position and orientation of the node, set by SetVolumeTransform() */
        Float32 orientation[ 4 ];               /**< x y z w */
        SVolume( void );
    };
    typedef GUCEF::vector< SVolume > TVolumeVector;

    CORE::CString lightingUnits;                /**< "physical" or "relative"; "": relative */
    CORE::CString sunNode;                      /**< the name of the node of the directional light that is the sun; empty: none */
    CLookSettings look;                         /**< the look that applies without a volume */
    SFog fog;
    SSky sky;
    SAmbient ambient;
    CScreenSpaceSettings screenSpace;           /**< the child "screenSpace": ambient occlusion, reflections, depth of field, motion blur */
    CVolumetricFogSettings volumetricFog;       /**< the child "volumetricFog": the froxel fog. It replaces the density of 'fog' (the fog sub render state keeps the aerial perspective) while it is on */
    EIndirectLighting indirectLighting;         /**< the attribute "indirectLighting": automatic, baked, voxel, field or none. A renderer without a kind draws the baked light alone */
    TVolumeVector volumes;

    CSceneLookDefinition( void );
    CSceneLookDefinition( const CSceneLookDefinition& src );
    virtual ~CSceneLookDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CSceneLookDefinition& operator=( const CSceneLookDefinition& src );

    /** Whether the lights are in physical units */
    bool IsPhysical( void ) const;

    /** Whether the definition holds anything: units, a look, fog, a sky, an ambient or volumes */
    bool IsEmpty( void ) const;

    /** Finite numbers, positive radii and extents, weights between 0 and 1, known sky kinds; 'problem' says why not */
    bool Validate( CORE::CString& problem ) const;

    /** Sets the world transform of the node of a volume; false for an index out of range */
    bool SetVolumeTransform( UInt32 index, const Float32 position[ 3 ], const Float32 orientation[ 4 ] );

    /**
     *  The look at a camera position: the settings of the definition with the volumes blended over them. A volume that
     *  contains the camera counts with its weight, one outside it by its weight times the fall off (SVolume::EFalloff)
     *  over its 'blendDistance'; volumes of a higher priority are applied later. 'out' is the result.
     */
    bool Blend( const Float32 cameraPosition[ 3 ], CLookSettings& out, CORE::CString& problem ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads a ".guplook.<codec>" file at a VFS path with the data store codec of its last extension and validates it; 'problem' says why not */
    static bool Load( const CORE::CString& vfsPath, CSceneLookDefinition& out, CORE::CString& problem );

    /** Writes the definition to a VFS path with the data store codec of its last extension */
    static bool Save( const CORE::CString& vfsPath, const CSceneLookDefinition& definition, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */
