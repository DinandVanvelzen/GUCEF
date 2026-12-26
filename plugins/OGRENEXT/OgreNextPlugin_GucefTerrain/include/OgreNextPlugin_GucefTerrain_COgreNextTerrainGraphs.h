/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreCommon.h"
#include "OgreHlmsPbsPrerequisites.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreHlmsSamplerblock.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#include "gucefMATERIAL_CMaterialGraphStagePlan.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#include "OgreNextPlugin_GucefTerrain_macros.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CMaterialGraphPieceWriter;
class COgreNextHlmsPbs;
class COgreNextMaterialExtension;

/*-------------------------------------------------------------------------*/

/**
 *  The material graphs that make layers of a terrain: their text for GucefTerrain_piece_all.any, their values in the parameter buffer and their
 *  textures, which go into the slots of the datablock that the terrain leaves free. Layers that sample the same texture share a slot.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_EXPORT_CPP COgreNextTerrainGraphs
{
    public:

    typedef GUCEF::vector< Ogre::PbsTextureTypes > TSlotVector;

    COgreNextTerrainGraphs( void );

    ~COgreNextTerrainGraphs();

    /** The slots that textures of graphs can have */
    void Create( COgreNextHlmsPbs& hlms, const TSlotVector& freeSlots );

    /** Before the HLMS goes. The datablock keeps the textures until it goes itself */
    void Clear( void );

    /** Reads the graph of a resource group for a layer of the terrain. Its number is GetCount() before the call. False with 'problem' when it cannot
     *  be drawn, for want of slots too; nothing changes then */
    bool Add( const CORE::CString& graphResource, const CORE::CString& resourceGroup, UInt32 layer, CORE::CString& problem );

    UInt32 GetCount( void ) const;

    /** Puts the textures into the datablock */
    void ApplyTextures( Ogre::HlmsPbsDatablock& datablock ) const;

    /** Puts the text and what it needs into the extension of the material */
    void AddTo( COgreNextMaterialExtension& extension ) const;

    /** Takes over the changes of parameter collections (COgreNextGraphMaterials) */
    void Update( void );

    private:

    /** A texture with its sampler: plain data */
    class CTexture
    {
        public:

        CORE::CString alias;
        Ogre::PbsTextureTypes slot;
        Ogre::TextureGpu* texture;
        Ogre::HlmsSamplerblock sampler;
    };

    /** A value of a parameter collection */
    class CCollectionValue
    {
        public:

        CORE::CString collection;
        CORE::CString name;
        UInt32 width;
        UInt32 offset;          /**< in floats */
    };

    /** The graph of a layer */
    class CGraph
    {
        public:

        CORE::CString text;
        UInt32 layer;
        UInt32 offset;          /**< of the values in the parameter buffer, 0 for none */
        UInt32 size;
        GUCEF::vector< Float32 > values;
        GUCEF::vector< CCollectionValue > collectionValues;
        CMaterialGraphPieceWriter* writer;  /**< has the properties for the text */
    };

    typedef GUCEF::vector< CTexture >   TTextureVector;
    typedef GUCEF::vector< CGraph >     TGraphVector;

    /** The writer is that of the graph from then on, when it gives true */
    bool AddWritten( const MATERIAL::CMaterialGraph& graph, const MATERIAL::CMaterialGraphStagePlan& plan, CMaterialGraphPieceWriter& writer, const CORE::CString& graphResource, const CORE::CString& resourceGroup, UInt32 layer, CORE::CString& problem );

    bool ReadCollectionValues( CGraph& graph ) const;

    COgreNextTerrainGraphs( const COgreNextTerrainGraphs& src );              /**< not implemented */
    COgreNextTerrainGraphs& operator=( const COgreNextTerrainGraphs& src );   /**< not implemented */

    private:

    COgreNextHlmsPbs* m_hlms;
    TSlotVector m_freeSlots;
    TTextureVector m_textures;
    TGraphVector m_graphs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H ? */
