/*
 *  pluginglueOGRE: The foliage definition: placement rules of foliage and grass, spawners and wind of materials, the data of a ".gupfoliage" file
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H
#define GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H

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

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How the scale of an instance is drawn between its minimum and maximum */
enum EFoliageScaling
{
    FOLIAGESCALING_UNIFORM = 0  ,   /**< one factor between scaleMin[ 0 ] and scaleMax[ 0 ] for all axes */
    FOLIAGESCALING_FREE         ,   /**< every axis on its own */
    FOLIAGESCALING_LOCKXY       ,
    FOLIAGESCALING_LOCKXZ       ,
    FOLIAGESCALING_LOCKYZ       ,

    FOLIAGESCALING_COUNT
};
typedef enum EFoliageScaling TFoliageScaling;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The placement rules of foliage and grass of an asset: how many instances of a mesh go where and how they look, the
 *  spawners that place them procedurally, and the wind that moves the vertices of the materials. Lengths are metres,
 *  angles degrees, densities instances per square metre. Stored as ".gupfoliage.<codec>" ("format": "gupfoliage", the codec is the last extension; a name that ends in ".gupfoliage" is JSON). This
 *  class holds data only: the placing and the drawing are the business of the runtime.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CFoliageDefinition : public CORE::CIDataNodeSerializable
{
    public:

    static const char* const FormatName;        /**< "gupfoliage" */
    static const UInt32 FormatVersion = 1;
    static const char* const FileExtension;     /**< "gupfoliage": the first of the two extensions, the codec is the second */
    static const char* const DefaultCodec;      /**< "json": the codec of a file name that ends in the format extension */

    /** One placement rule for one mesh: a foliage type, or one variety of a grass type */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SType
    {
        CORE::CString name;
        CORE::CString mesh;                         /**< resource name of the cooked scene of the mesh; empty: none */
        CORE::CString source;                       /**< VFS path of the source asset of the mesh */
        Float32 densityPerSquareMetre;
        Float32 radius;                             /**< the minimum distance between instances, metres */
        TFoliageScaling scaling;
        Float32 scaleMin[ 3 ];                      /**< x y z; uniform scaling uses [ 0 ] */
        Float32 scaleMax[ 3 ];
        bool alignToNormal;
        Float32 alignMaxAngle;                      /**< degrees */
        bool randomYaw;
        Float32 randomPitchAngle;                   /**< degrees */
        Float32 groundSlopeMin;                     /**< degrees */
        Float32 groundSlopeMax;
        Float32 heightMin;                          /**< metres along the up axis */
        Float32 heightMax;
        Float32 zOffsetMin;                         /**< metres */
        Float32 zOffsetMax;
        Float32 visibleFrom;                        /**< metres from the camera where the instance starts to fade in; 0: from the start */
        Float32 visibleTo;                          /**< metres from the camera beyond which it is not drawn; 0: no limit */
        Float32 windDisableDistance;                /**< metres beyond which the wind stops; 0: never */
        bool castShadows;
        CORE::CString collisionProfile;
        CORE::CString::StringVector includeLayers;  /**< landscape layers the type grows on; none: all */
        CORE::CString::StringVector excludeLayers;
        Float32 minimumLayerWeight;
        Float32 minimumExclusionLayerWeight;
        bool useGrid;                               /**< grass: placement on a grid with jitter */
        Float32 placementJitter;                    /**< 0..1 */
        CORE::CDataNode extras;                     /**< the settings of the source that have no member, by the name of the source */

        SType( void );
    };
    typedef GUCEF::vector< SType > TTypeVector;

    /** A named list of varieties that a terrain scatters over its layers */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SGrassType
    {
        CORE::CString name;
        TTypeVector varieties;
        CORE::CDataNode extras;

        SGrassType( void );
    };
    typedef GUCEF::vector< SGrassType > TGrassTypeVector;

    TTypeVector types;
    TGrassTypeVector grassTypes;
    CORE::CDataNode spawners;                   /**< the procedural spawners as the cooker stored them: a child per spawner */
    CORE::CDataNode wind;                       /**< the wind descriptions: a child per cooked material name, the object of the material extension GUCEF_foliage_wind */

    CFoliageDefinition( void );
    CFoliageDefinition( const CFoliageDefinition& src );
    virtual ~CFoliageDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CFoliageDefinition& operator=( const CFoliageDefinition& src );

    const SType* FindType( const CORE::CString& name ) const;

    /** Whether the definition holds anything: types, grass types, spawners or wind */
    bool IsEmpty( void ) const;

    /**
     *  Types and varieties with a name, unique names among the types and among the grass types, finite numbers, densities
     *  and lengths that are not negative, scale and other intervals with the minimum not above the maximum, a jitter
     *  between 0 and 1, a visibility range that ends after it starts
     */
    bool Validate( CORE::CString& problem ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* ScalingToString( TFoliageScaling scaling );
    static bool StringToScaling( const CORE::CString& text, TFoliageScaling& scaling );

    /** The data store codec of a file name: its last extension; "json" for a name that ends in ".gupfoliage" or has no extension */
    static CORE::CString GetCodecOfFileName( const CORE::CString& fileName );

    /** Reads a ".gupfoliage.<codec>" file at a VFS path through the data store codec of its last extension and validates it; 'problem' says why not */
    static bool Load( const CORE::CString& vfsPath, CFoliageDefinition& out, CORE::CString& problem );
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H ? */
