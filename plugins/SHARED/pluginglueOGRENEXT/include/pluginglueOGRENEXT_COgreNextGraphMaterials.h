/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreHlmsJson.h>
#include <OgreHlmsPbs.h>
#include <OgreHlmsPbsDatablock.h>

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#include "gucefMATERIAL_CMaterialParameterCollection.h"
#define GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#endif /* GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#include "pluginglueOGRENEXT_CGraphMaterialBinding.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H ? */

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

/**
 *  The datablocks that are drawn with a material graph from a resource group, and their part of the material files of OgreNext:
 *
 *      "gucef" : { "graph" : "stone.gupmatgraph.json", "parameters" : { "Tint" : [ 1, 0.5, 0.2 ] }, "textures" : { "Colour" : "stone.dds" } }
 *
 *  The graph is the document of MATERIAL::CMaterialGraph. A parameter or a texture that is not named has the default value of the graph. When the graph cannot be drawn the datablock
 *  keeps what the rest of the material file gives it, and the log has the reason. An application with the stock HLMS draws the same.
 *
 *  The member can name an impostor instead of a graph (COgreNextImpostorMaterial): "gucef" : { "impostor" : "tree_impostor.gupimpostor.json" }
 *
 *  COgreNextHlmsPbs has one of its own.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextGraphMaterials
{
    public:

    typedef GUCEF::map< CORE::CString, CORE::CString >  TTextureNameMap;    /**< the resource of a texture by its name in the graph */

    /** The name of the member in a material file */
    static const char* const JsonMember;

    COgreNextGraphMaterials( COgreNextHlmsPbs& hlms );

    /** The datablocks can be gone at that time: they are not touched */
    ~COgreNextGraphMaterials();

    /**
     *  Draws the datablock with a graph of a resource group. False with the reason when it cannot be drawn; the datablock stays as it was.
     *  The binding goes when the datablock is destroyed.
     */
    bool SetGraph( Ogre::HlmsPbsDatablock& datablock, const CORE::CString& graphResource, const TTextureNameMap& textures, const CORE::CString& resourceGroup, CORE::CString& problem );

    /** Makes the datablock the material of an impostor of a resource group, instead of a graph that it has. False with the reason */
    bool SetImpostor( Ogre::HlmsPbsDatablock& datablock, const CORE::CString& definitionResource, const CORE::CString& resourceGroup, CORE::CString& problem );

    /** The definition of the impostor of a datablock, empty for none */
    CORE::CString GetImpostor( const Ogre::HlmsDatablock& datablock ) const;

    /** The datablock draws with its own values */
    void RemoveGraph( const Ogre::HlmsDatablock& datablock );

    /** NULL when the datablock has no graph from here */
    CGraphMaterialBinding* GetBinding( const Ogre::HlmsDatablock& datablock ) const;

    /** Sets an entry of a parameter collection in all graphs that read it, those that come later included */
    void SetCollectionValue( const CORE::CString& collection, const CORE::CString& name, const Float32* values, UInt32 count );

    /** Sets the defaults of a collection; an entry that was set already keeps its value */
    void LoadCollection( const CORE::CString& collection, const MATERIAL::CMaterialParameterCollection& defaults );

    /** The value that was set, or else the one that a graph has. False without either */
    bool GetCollectionValue( const CORE::CString& collection, const CORE::CString& name, Float32 values[ 4 ] ) const;

    /** Reads the member of a datablock in a material file, when it has one */
    void LoadJson( const rapidjson::Value& material, Ogre::HlmsPbsDatablock& datablock, const CORE::CString& resourceGroup );

    /** Adds the member of a datablock to the text of a material file, when it has a graph */
    void SaveJson( const Ogre::HlmsDatablock& datablock, Ogre::String& text ) const;

    /** Takes out what belongs to a datablock that is gone and had the address of a new one */
    void Forget( const Ogre::HlmsDatablock* datablock );

    private:

    /** A datablock with its graph */
    class CEntry
    {
        public:

        Ogre::IdString name;
        CORE::CString graphResource;
        TTextureNameMap textures;
        CGraphMaterialBinding* binding;
    };
    typedef GUCEF::map< const Ogre::HlmsDatablock*, CEntry >    TEntryMap;

    /** A datablock with the definition of its impostor */
    class CImpostor
    {
        public:

        Ogre::IdString name;
        CORE::CString definitionResource;
    };
    typedef GUCEF::map< const Ogre::HlmsDatablock*, CImpostor > TImpostorMap;

    class CCollectionValue
    {
        public:

        CCollectionValue( void );

        Float32 values[ 4 ];
        UInt32 count;
    };
    typedef GUCEF::map< CORE::CString, CCollectionValue >   TValueMap;      /**< by the name of the entry */
    typedef GUCEF::map< CORE::CString, TValueMap >          TCollectionMap;

    void RemoveDestroyed( void );
    bool IsCollectionValueSet( const CORE::CString& collection, const CORE::CString& name ) const;

    COgreNextGraphMaterials( const COgreNextGraphMaterials& src );              /**< not implemented */
    COgreNextGraphMaterials& operator=( const COgreNextGraphMaterials& src );   /**< not implemented */

    private:

    COgreNextHlmsPbs& m_hlms;
    TEntryMap m_entries;
    TImpostorMap m_impostors;
    TCollectionMap m_collections;       /**< what was set */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */
