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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreRenderSystem.h>
#include <OgreResourceGroupManager.h>
#include <OgreTextureFilters.h>
#include <OgreTextureGpuManager.h>
#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H
#include "pluginglueOGRENEXT_COgreNextImpostorMaterial.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#include "pluginglueOGRENEXT_COgreNextGraphMaterials.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const COgreNextGraphMaterials::JsonMember = "gucef";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
SetDefaultResource( MATERIAL::CMaterialGraph& graph, const CORE::CString& texture, const CORE::CString& resource )
{GUCEF_TRACE;

    for ( CORE::CDataNode* t = graph.textures.GetFirstChild(); GUCEF_NULL != t; t = t->GetNext() )
    {
        if ( t->GetAttributeValueOrChildValueByName( "name" ).AsString() == texture )
        {
            t->SetAttribute( "default", resource );
            return true;
        }
    }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextGraphMaterials::CCollectionValue::CCollectionValue( void )
    : count( 0 )
{GUCEF_TRACE;

    values[ 0 ] = values[ 1 ] = values[ 2 ] = values[ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextGraphMaterials::COgreNextGraphMaterials( COgreNextHlmsPbs& hlms )
    : m_hlms( hlms )
    , m_entries()
    , m_impostors()
    , m_collections()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextGraphMaterials::~COgreNextGraphMaterials()
{GUCEF_TRACE;

    while ( !m_entries.empty() )
        Forget( (*m_entries.begin()).first );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphMaterials::Forget( const Ogre::HlmsDatablock* datablock )
{GUCEF_TRACE;

    m_impostors.erase( datablock );
    const TEntryMap::iterator i = m_entries.find( datablock );
    if ( i == m_entries.end() )
        return;
    (*i).second.binding->Abandon();
    GUCEF_DELETE (*i).second.binding;
    m_entries.erase( i );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphMaterials::RemoveDestroyed( void )
{GUCEF_TRACE;

    // the HLMS tells nobody that a datablock is destroyed
    TEntryMap::iterator i = m_entries.begin();
    while ( i != m_entries.end() )
    {
        const Ogre::HlmsDatablock* datablock = (*i).first;
        const Ogre::IdString name = (*i).second.name;
        ++i;
        if ( m_hlms.getDatablock( name ) != datablock )
            Forget( datablock );
    }
    TImpostorMap::iterator p = m_impostors.begin();
    while ( p != m_impostors.end() )
    {
        const TImpostorMap::iterator impostor = p++;
        if ( m_hlms.getDatablock( (*impostor).second.name ) != (*impostor).first )
            m_impostors.erase( impostor );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGraphMaterials::SetImpostor( Ogre::HlmsPbsDatablock& datablock, const CORE::CString& definitionResource, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    RemoveDestroyed();
    RemoveGraph( datablock );
    if ( !COgreNextImpostorMaterial::Apply( m_hlms, datablock, definitionResource, resourceGroup, problem ) )
        return false;
    CImpostor& impostor = m_impostors[ &datablock ];
    impostor.name = datablock.getName();
    impostor.definitionResource = definitionResource;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextGraphMaterials::GetImpostor( const Ogre::HlmsDatablock& datablock ) const
{GUCEF_TRACE;

    const TImpostorMap::const_iterator i = m_impostors.find( &datablock );
    return i != m_impostors.end() ? (*i).second.definitionResource : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGraphMaterials::SetGraph( Ogre::HlmsPbsDatablock& datablock, const CORE::CString& graphResource, const TTextureNameMap& textures, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    RemoveDestroyed();

    CORE::CDataNode document;
    if ( !COgreNextSceneExtras::ReadDocument( graphResource, resourceGroup, document, problem ) )
        return false;
    MATERIAL::CMaterialGraph graph;
    if ( !graph.Deserialize( document ) )
    {
        problem = "The document " + graphResource + " is not a material graph";
        return false;
    }

    // the textures are resources like the default ones of the graph
    for ( TTextureNameMap::const_iterator t=textures.begin(); t!=textures.end(); ++t )
    {
        if ( !SetDefaultResource( graph, (*t).first, (*t).second ) )
        {
            problem = "The material graph " + graphResource + " has no texture " + (*t).first;
            return false;
        }
    }

    CGraphMaterialBinding* binding = GetBinding( datablock );
    const bool isNew = GUCEF_NULL == binding;
    if ( isNew )
        binding = GUCEF_NEW CGraphMaterialBinding( m_hlms, datablock );
    if ( !binding->Create( graph, CGraphMaterialBinding::TTextureMap(), resourceGroup, problem ) )
    {
        problem = "The material graph " + graphResource + " cannot be drawn: " + problem;
        if ( isNew )
            GUCEF_DELETE binding;
        return false;
    }
    CEntry& entry = m_entries[ &datablock ];
    entry.name = datablock.getName();
    entry.graphResource = graphResource;
    entry.textures = textures;
    entry.binding = binding;
    m_impostors.erase( &datablock );
    for ( TCollectionMap::const_iterator c=m_collections.begin(); c!=m_collections.end(); ++c )
        for ( TValueMap::const_iterator v=(*c).second.begin(); v!=(*c).second.end(); ++v )
            binding->SetCollectionValue( (*c).first, (*v).first, (*v).second.values, (*v).second.count );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphMaterials::SetCollectionValue( const CORE::CString& collection, const CORE::CString& name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( collection.IsNULLOrEmpty() || 0 == count )
        return;
    CCollectionValue& value = m_collections[ collection ][ name ];
    value.count = count < 4 ? count : 4;
    for ( UInt32 c=0; c<value.count; ++c )
        value.values[ c ] = values[ c ];
    for ( TEntryMap::iterator i=m_entries.begin(); i!=m_entries.end(); ++i )
        (*i).second.binding->SetCollectionValue( collection, name, value.values, value.count );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGraphMaterials::IsCollectionValueSet( const CORE::CString& collection, const CORE::CString& name ) const
{GUCEF_TRACE;

    const TCollectionMap::const_iterator c = m_collections.find( collection );
    return c != m_collections.end() && (*c).second.end() != (*c).second.find( name );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphMaterials::LoadCollection( const CORE::CString& collection, const MATERIAL::CMaterialParameterCollection& defaults )
{GUCEF_TRACE;

    typedef MATERIAL::CMaterialParameterCollection TCollection;
    for ( TCollection::TScalarMap::const_iterator s=defaults.scalars.begin(); s!=defaults.scalars.end(); ++s )
        if ( !IsCollectionValueSet( collection, (*s).first ) )
            SetCollectionValue( collection, (*s).first, &(*s).second, 1 );
    for ( TCollection::TVectorMap::const_iterator v=defaults.vectors.begin(); v!=defaults.vectors.end(); ++v )
        if ( !IsCollectionValueSet( collection, (*v).first ) )
            SetCollectionValue( collection, (*v).first, (*v).second.value, 4 );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGraphMaterials::GetCollectionValue( const CORE::CString& collection, const CORE::CString& name, Float32 values[ 4 ] ) const
{GUCEF_TRACE;

    const TCollectionMap::const_iterator c = m_collections.find( collection );
    if ( c != m_collections.end() )
    {
        const TValueMap::const_iterator v = (*c).second.find( name );
        if ( v != (*c).second.end() )
        {
            for ( UInt32 k=0; k<4; ++k )
                values[ k ] = 1 == (*v).second.count ? (*v).second.values[ 0 ] : (*v).second.values[ k ];
            return true;
        }
    }
    UInt32 width = 0;
    for ( TEntryMap::const_iterator i=m_entries.begin(); i!=m_entries.end(); ++i )
        if ( (*i).second.binding->GetCollectionValue( collection, name, values, width ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphMaterials::RemoveGraph( const Ogre::HlmsDatablock& datablock )
{GUCEF_TRACE;

    const TEntryMap::iterator i = m_entries.find( &datablock );
    if ( i == m_entries.end() )
        return;
    GUCEF_DELETE (*i).second.binding;
    m_entries.erase( i );
}

/*-------------------------------------------------------------------------*/

CGraphMaterialBinding*
COgreNextGraphMaterials::GetBinding( const Ogre::HlmsDatablock& datablock ) const
{GUCEF_TRACE;

    const TEntryMap::const_iterator i = m_entries.find( &datablock );
    return i != m_entries.end() ? (*i).second.binding : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphMaterials::LoadJson( const rapidjson::Value& material, Ogre::HlmsPbsDatablock& datablock, const CORE::CString& resourceGroup )
{GUCEF_TRACE;

    typedef rapidjson::Value::ConstMemberIterator TMember;
    const TMember member = material.FindMember( JsonMember );
    if ( member == material.MemberEnd() || !member->value.IsObject() )
        return;
    const rapidjson::Value& own = member->value;
    const TMember impostor = own.FindMember( "impostor" );
    if ( impostor != own.MemberEnd() && impostor->value.IsString() )
    {
        CORE::CString reason;
        if ( !SetImpostor( datablock, impostor->value.GetString(), resourceGroup, reason ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextGraphMaterials: the material " << datablock.getName().getFriendlyText().c_str() << " has its values without its impostor: " << reason );
        return;
    }
    const TMember graph = own.FindMember( "graph" );
    if ( graph == own.MemberEnd() || !graph->value.IsString() )
        return;

    TTextureNameMap textures;
    const TMember names = own.FindMember( "textures" );
    if ( names != own.MemberEnd() && names->value.IsObject() )
        for ( TMember t=names->value.MemberBegin(); t!=names->value.MemberEnd(); ++t )
            if ( t->value.IsString() )
                textures[ t->name.GetString() ] = t->value.GetString();

    CORE::CString problem;
    if ( !SetGraph( datablock, graph->value.GetString(), textures, resourceGroup, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextGraphMaterials: the material " << datablock.getName().getFriendlyText().c_str() << " has its values without a graph: " << problem );
        return;
    }

    const TMember parameters = own.FindMember( "parameters" );
    if ( parameters == own.MemberEnd() || !parameters->value.IsObject() )
        return;
    CGraphMaterialBinding* binding = GetBinding( datablock );
    for ( TMember p=parameters->value.MemberBegin(); p!=parameters->value.MemberEnd(); ++p )
    {
        Float32 values[ 4 ];
        UInt32 count = 0;
        if ( p->value.IsNumber() )
            values[ count++ ] = (Float32) p->value.GetDouble();
        else
        if ( p->value.IsArray() )
            for ( rapidjson::SizeType c=0; c<p->value.Size() && count<4; ++c )
                values[ count++ ] = p->value[ c ].IsNumber() ? (Float32) p->value[ c ].GetDouble() : 0.0f;
        if ( !binding->SetParameter( p->name.GetString(), values, count ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextGraphMaterials: the material " << datablock.getName().getFriendlyText().c_str() << " sets the parameter " << p->name.GetString() << ", which its graph does not use" );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphMaterials::SaveJson( const Ogre::HlmsDatablock& datablock, Ogre::String& text ) const
{GUCEF_TRACE;

    const CORE::CString impostor = GetImpostor( datablock );
    const TEntryMap::const_iterator i = m_entries.find( &datablock );
    if ( i == m_entries.end() && impostor.IsNULLOrEmpty() )
        return;

    rapidjson::StringBuffer buffer;
    rapidjson::Writer< rapidjson::StringBuffer > writer( buffer );
    writer.StartObject();
    if ( !impostor.IsNULLOrEmpty() )
    {
        writer.Key( "impostor" );
        writer.String( impostor.C_String() );
        writer.EndObject();
        text += ",\n\t\t\t\"";
        text += JsonMember;
        text += "\" : ";
        text += buffer.GetString();
        return;
    }
    const CEntry& entry = (*i).second;
    writer.Key( "graph" );
    writer.String( entry.graphResource.C_String() );
    writer.Key( "parameters" );
    writer.StartObject();
    const MATERIAL::CMaterialGraphStagePlan::TValueVector& all = entry.binding->GetPlan().GetValues();
    for ( size_t v=0; v<all.size(); ++v )
    {
        Float32 values[ 4 ];
        UInt32 width = 0;
        if ( all[ v ].collectionIndex >= 0 || !entry.binding->GetParameter( all[ v ].name, values, width ) )
            continue;
        writer.Key( all[ v ].name.C_String() );
        writer.StartArray();
        for ( UInt32 c=0; c<width; ++c )
            writer.Double( values[ c ] );
        writer.EndArray();
    }
    writer.EndObject();
    writer.Key( "textures" );
    writer.StartObject();
    for ( TTextureNameMap::const_iterator t=entry.textures.begin(); t!=entry.textures.end(); ++t )
    {
        writer.Key( (*t).first.C_String() );
        writer.String( (*t).second.C_String() );
    }
    writer.EndObject();
    writer.EndObject();

    text += ",\n\t\t\t\"";
    text += JsonMember;
    text += "\" : ";
    text += buffer.GetString();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
