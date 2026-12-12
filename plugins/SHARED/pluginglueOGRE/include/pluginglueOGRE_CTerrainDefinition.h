/*
 *  pluginglueOGRE: The definition of a terrain: heights, layers and pages, the data of a ".gupterrain" file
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A terrain as the runtime builds it: a grid of 16 bit heights (a raw ".r16" file, little endian, row major, row 0 first),
 *  cut in square pages of pageQuads quads (a power of two; pages of pageQuads + 1 vertices), with per page the layers it uses
 *  and one blend image per layer except the first (the base). Stored as ".gupterrain" (JSON, "format": "gupterrain").
 *
 *  The grid: column c lies at x = c * spacing and row r at z = r * spacing in the local space of the node of the terrain, the
 *  height of a sample is bias + scale * sample along +Y. Page (i, j) covers the columns i * pageQuads .. (i + 1) * pageQuads
 *  and the rows j * pageQuads .. (j + 1) * pageQuads. The heights file holds the padded grid of
 *  pagesX * pageQuads + 1 columns by pagesZ * pageQuads + 1 rows, so 'columns' and 'rows' are at least that many.
 *  This class holds data only and has no dependency on the Ogre terrain component.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CTerrainDefinition : public CORE::CIDataNodeSerializable
{
    public:

    static const char* const FormatName;        /**< "gupterrain" */
    static const UInt32 FormatVersion = 1;
    static const char* const FileExtension;     /**< "gupterrain" */

    /** A layer of the terrain: its two textures in the layout of the Ogre terrain material and the length of one repeat */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SLayer
    {
        CORE::CString name;
        CORE::CString albedoSpecular;           /**< resource name: albedo in RGB, specular in A */
        CORE::CString normalHeight;             /**< resource name: normal in RGB, height in A */
        Float32 repeat;                         /**< world length of one repeat of the textures, metres */
        CORE::CString::StringVector grassTypes; /**< names of the grass types (of the foliage file of the terrain) that grow on the layer */

        SLayer( void );
    };
    typedef GUCEF::vector< SLayer > TLayerVector;

    /** A page: its place, the layers it uses (indices into the layers of the terrain, base first) and the blend images of all but the base */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SPage
    {
        UInt32 x;
        UInt32 z;
        GUCEF::vector< UInt32 > layers;
        CORE::CString::StringVector blend;      /**< resource names of 8 bit grey images of pageQuads + 1 square: one per layer after the first */

        SPage( void );
    };
    typedef GUCEF::vector< SPage > TPageVector;

    CORE::CString name;
    CORE::CString heightFile;                   /**< resource name of the raw heights */
    CORE::CString foliageFile;                  /**< resource name of the ".gupfoliage" file that holds the grass types the layers name; empty for none */
    UInt32 columns;                             /**< samples per row of the heights file */
    UInt32 rows;
    Float32 heightScale;
    Float32 heightBias;
    Float32 spacing;                            /**< metres between neighbouring vertices, equal along x and z */
    UInt32 pageQuads;
    UInt32 pagesX;
    UInt32 pagesZ;
    TLayerVector layers;
    TPageVector pages;
    CORE::CString::StringVector approximations; /**< what the cooker left out or approximated, as text */

    CTerrainDefinition( void );
    CTerrainDefinition( const CTerrainDefinition& src );
    virtual ~CTerrainDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CTerrainDefinition& operator=( const CTerrainDefinition& src );

    /**
     *  A height file and a grid of at least pagesX * pageQuads + 1 by pagesZ * pageQuads + 1 samples, a positive spacing, a
     *  pageQuads that is a power of two of at least 2, layers with their textures, pagesX * pagesZ pages with distinct places
     *  inside the page grid, each with at least one layer, layer indices inside the layers and one blend image per layer but the first
     */
    bool Validate( CORE::CString& problem ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads a ".gupterrain" file at a VFS path through the JSON codec and validates it; 'problem' says why not */
    static bool Load( const CORE::CString& vfsPath, CTerrainDefinition& out, CORE::CString& problem );

    /** The same for a definition that is read from an access (the content of a resource of a resource group, for example) */
    static bool Load( CORE::CIOAccess& access, CTerrainDefinition& out, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */
