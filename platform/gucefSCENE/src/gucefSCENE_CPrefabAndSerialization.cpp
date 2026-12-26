/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#include "gucefSCENE_CPrefabAndSerialization.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CPrefabDefinition                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

CPrefabDefinition::CPrefabDefinition( void )
    : m_prefabId()
    , m_revision( 1U )
    , m_slots()
    , m_nested()
{
}

CPrefabDefinition::CPrefabDefinition( const CORE::CString& prefabId, UInt32 revision )
    : m_prefabId( prefabId )
    , m_revision( revision )
    , m_slots()
    , m_nested()
{
}

UInt32
CPrefabDefinition::AddSlot( const SPrefabSlotDef& slot )
{
    m_slots.push_back( slot );
    return static_cast< UInt32 >( m_slots.size() - 1U );
}

const SPrefabSlotDef*
CPrefabDefinition::FindSlot( UInt32 slotId ) const
{
    for ( size_t i = 0U; i < m_slots.size(); ++i )
    {
        if ( m_slots[ i ].slotId == slotId )
            return &m_slots[ i ];
    }
    return GUCEF_NULL;
}

SPrefabSlotDef*
CPrefabDefinition::FindSlotMutable( UInt32 slotId )
{
    for ( size_t i = 0U; i < m_slots.size(); ++i )
    {
        if ( m_slots[ i ].slotId == slotId )
            return &m_slots[ i ];
    }
    return GUCEF_NULL;
}

void
CPrefabDefinition::AddNestedPrefab( const SNestedPrefabRef& nested )
{
    m_nested.push_back( nested );
}

void
CPrefabDefinition::Clear( void )
{
    m_slots.clear();
    m_nested.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CPrefabOverridePatch                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

CPrefabOverridePatch::CPrefabOverridePatch( void )
    : m_records()
{
}

void
CPrefabOverridePatch::AddRecord( const SPrefabOverrideRecord& rec )
{
    m_records.push_back( rec );
}

void
CPrefabOverridePatch::Clear( void )
{
    m_records.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CPrefabLibrary                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPrefabLibrary::CPrefabLibrary( void )
    : m_prefabs()
{
}

void
CPrefabLibrary::RegisterPrefab( const CPrefabDefinition& def )
{
    for ( size_t i = 0U; i < m_prefabs.size(); ++i )
    {
        if ( m_prefabs[ i ].GetPrefabId() == def.GetPrefabId() )
        {
            m_prefabs[ i ] = def;
            return;
        }
    }
    m_prefabs.push_back( def );
}

const CPrefabDefinition*
CPrefabLibrary::FindPrefab( const CORE::CString& prefabId ) const
{
    for ( size_t i = 0U; i < m_prefabs.size(); ++i )
    {
        if ( m_prefabs[ i ].GetPrefabId() == prefabId )
            return &m_prefabs[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CPrefabInstantiator                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

static SEntityId
LookupMappedEntity( const GUCEF::vector< SSlotToEntityMapping >& map, UInt32 slotId )
{
    for ( size_t i = 0U; i < map.size(); ++i )
    {
        if ( map[ i ].slotId == slotId )
            return map[ i ].entity;
    }
    return SEntityId::Invalid();
}

static bool
FlattenPrefabRecursive(
    const CPrefabLibrary& library,
    const CORE::CString& prefabId,
    UInt32 slotIdOffset,
    UInt32 parentOverrideSlotId,
    const Float64 posOffset[ 3 ],
    UInt32 depth,
    GUCEF::vector< SPrefabSlotDef >& outSlots )
{
    if ( depth > 16U )
        return false;

    const CPrefabDefinition* def = library.FindPrefab( prefabId );
    if ( GUCEF_NULL == def )
        return false;

    for ( UInt32 i = 0U; i < def->GetSlotCount(); ++i )
    {
        SPrefabSlotDef copy = def->GetSlotAt( i );
        copy.slotId += slotIdOffset;
        if ( GUCEF_UINT32MAX == copy.parentSlotId )
        {
            copy.parentSlotId = parentOverrideSlotId;
            copy.localPos[ 0 ] += posOffset[ 0 ];
            copy.localPos[ 1 ] += posOffset[ 1 ];
            copy.localPos[ 2 ] += posOffset[ 2 ];
        }
        else
        {
            copy.parentSlotId += slotIdOffset;
        }
        for ( size_t li = 0U; li < copy.links.size(); ++li )
        {
            if ( GUCEF_UINT32MAX != copy.links[ li ].targetSlotId )
                copy.links[ li ].targetSlotId += slotIdOffset;
        }
        outSlots.push_back( copy );
    }

    for ( UInt32 ni = 0U; ni < def->GetNestedPrefabCount(); ++ni )
    {
        const SNestedPrefabRef& nref = def->GetNestedPrefabAt( ni );
        const UInt32 nestedParent = ( GUCEF_UINT32MAX == nref.parentSlotId )
            ? parentOverrideSlotId
            : ( nref.parentSlotId + slotIdOffset );
        const Float64 childOffset[ 3 ] = { nref.offsetPos[ 0 ], nref.offsetPos[ 1 ], nref.offsetPos[ 2 ] };
        if ( !FlattenPrefabRecursive( library, nref.nestedPrefabId, nref.anchorSlotId + slotIdOffset, nestedParent, childOffset, depth + 1U, outSlots ) )
            return false;
    }

    return true;
}

TSceneResult
CPrefabInstantiator::Instantiate(
    CSceneWorld& world,
    const CPrefabLibrary& library,
    const CORE::CString& rootPrefabId,
    const CPrefabOverridePatch* overridePatch,
    SEntityId& outRootEntity,
    GUCEF::vector< SSlotToEntityMapping >& outSlotMap,
    GUCEF::vector< SOrphanedOverrideRecord >& outOrphans )
{
    outRootEntity = SEntityId::Invalid();
    outSlotMap.clear();
    outOrphans.clear();

    GUCEF::vector< SPrefabSlotDef > flatSlots;
    const Float64 zeroOffset[ 3 ] = { 0.0, 0.0, 0.0 };
    if ( !FlattenPrefabRecursive( library, rootPrefabId, 0U, GUCEF_UINT32MAX, zeroOffset, 0U, flatSlots ) )
        return SCENERESULT_NOT_FOUND;

    if ( flatSlots.empty() )
        return SCENERESULT_INVALID_ARGUMENT;

    /* Pass 1: allocate entities for all flattened slots */
    for ( size_t i = 0U; i < flatSlots.size(); ++i )
    {
        const SPrefabSlotDef& sdef = flatSlots[ i ];
        const SEntityId e = world.CreateEntity();
        world.ActivateEntity( e );

        SSlotToEntityMapping mapping;
        mapping.slotId = sdef.slotId;
        mapping.entity = e;
        outSlotMap.push_back( mapping );

        if ( !outRootEntity.IsValid() && GUCEF_UINT32MAX == sdef.parentSlotId )
            outRootEntity = e;

        if ( !sdef.name.IsNULLOrEmpty() )
        {
            SNameTagComponent* nt = world.AddOrGetComponent< SNameTagComponent >( e, "NameTag" );
            if ( GUCEF_NULL != nt )
                nt->name = sdef.name;
        }

        const CSceneWorld::TPos3 pos( sdef.localPos[ 0 ], sdef.localPos[ 1 ], sdef.localPos[ 2 ] );
        const CSceneWorld::TQuat rot = CSceneWorld::TQuat::FromXYZW(
                                      static_cast< Float32 >( sdef.localRotXYZW[ 0 ] ),
                                      static_cast< Float32 >( sdef.localRotXYZW[ 1 ] ),
                                      static_cast< Float32 >( sdef.localRotXYZW[ 2 ] ),
                                      static_cast< Float32 >( sdef.localRotXYZW[ 3 ] ) );
        const CSceneWorld::TVec3 scale( static_cast< Float32 >( sdef.localScale[ 0 ] ),
                                        static_cast< Float32 >( sdef.localScale[ 1 ] ),
                                        static_cast< Float32 >( sdef.localScale[ 2 ] ) );
        world.SetLocalTransform( e, pos, rot, scale );

        for ( size_t ci = 0U; ci < sdef.components.size(); ++ci )
        {
            const SPrefabComponentEntry& ce = sdef.components[ ci ];
            const TComponentTypeId tid = CComponentRegistry::ComputeTypeId( ce.typeName.C_String() );
            void* mem = world.AddOrGetComponentRaw( e, tid );
            if ( GUCEF_NULL != mem )
            {
                const CORE::CDataNode* fnode = ce.data.GetFirstChild();
                while ( GUCEF_NULL != fnode )
                {
                    world.GetComponentRegistry().WriteFieldFromNode( tid, mem, fnode->GetName().C_String(), *fnode );
                    fnode = fnode->GetNext();
                }
            }
        }
    }

    /* Pass 2: connect hierarchy */
    for ( size_t i = 0U; i < flatSlots.size(); ++i )
    {
        const SPrefabSlotDef& sdef = flatSlots[ i ];
        if ( GUCEF_UINT32MAX != sdef.parentSlotId )
        {
            const SEntityId child = LookupMappedEntity( outSlotMap, sdef.slotId );
            const SEntityId parent = LookupMappedEntity( outSlotMap, sdef.parentSlotId );
            if ( child.IsValid() && parent.IsValid() )
                world.SetParent( child, parent, sdef.socketName );
        }
    }

    /* Pass 3: remap slotId-based cross-entity links */
    for ( size_t i = 0U; i < flatSlots.size(); ++i )
    {
        const SPrefabSlotDef& sdef = flatSlots[ i ];
        const SEntityId srcEntity = LookupMappedEntity( outSlotMap, sdef.slotId );
        for ( size_t li = 0U; li < sdef.links.size(); ++li )
        {
            const SPrefabLinkEntry& link = sdef.links[ li ];
            const SEntityId targetEntity = LookupMappedEntity( outSlotMap, link.targetSlotId );
            const TComponentTypeId tid = CComponentRegistry::ComputeTypeId( link.sourceComponentType.C_String() );
            void* mem = world.GetComponentRaw( srcEntity, tid );
            if ( GUCEF_NULL != mem && targetEntity.IsValid() )
            {
                CORE::CDataNode refNode( link.sourceFieldName );
                refNode.SetValue( CORE::CVariant( targetEntity.ToPackedUInt64() ) );
                world.GetComponentRegistry().WriteFieldFromNode( tid, mem, link.sourceFieldName.C_String(), refNode );
            }
        }
    }

    /* Pass 4: apply override patch */
    if ( GUCEF_NULL != overridePatch )
    {
        for ( UInt32 oi = 0U; oi < overridePatch->GetRecordCount(); ++oi )
        {
            const SPrefabOverrideRecord& rec = overridePatch->GetRecordAt( oi );
            if ( PREFABOP_ADD_CHILD_ENTITY == rec.op )
            {
                const SEntityId newEntity = world.CreateEntity();
                world.ActivateEntity( newEntity );
                SSlotToEntityMapping m;
                m.slotId = rec.secondarySlotId;
                m.entity = newEntity;
                outSlotMap.push_back( m );
                const SEntityId parent = LookupMappedEntity( outSlotMap, rec.targetSlotId );
                if ( parent.IsValid() )
                    world.SetParent( newEntity, parent );
                continue;
            }

            const SEntityId target = LookupMappedEntity( outSlotMap, rec.targetSlotId );
            if ( !target.IsValid() || !world.IsAlive( target ) )
            {
                SOrphanedOverrideRecord orphan;
                orphan.overrideIndex = oi;
                orphan.op = rec.op;
                orphan.targetSlotId = rec.targetSlotId;
                orphan.reason = "Target slotId not found in flattened prefab";
                outOrphans.push_back( orphan );
                continue;
            }

            switch ( rec.op )
            {
                case PREFABOP_SET_FIELD:
                {
                    const TComponentTypeId tid = CComponentRegistry::ComputeTypeId( rec.componentType.C_String() );
                    void* mem = world.GetComponentRaw( target, tid );
                    if ( GUCEF_NULL == mem ||
                         !world.GetComponentRegistry().WriteFieldFromNode( tid, mem, rec.fieldName.C_String(), rec.valueNode ) )
                    {
                        SOrphanedOverrideRecord orphan;
                        orphan.overrideIndex = oi;
                        orphan.op = rec.op;
                        orphan.targetSlotId = rec.targetSlotId;
                        orphan.reason = "Component or field missing on target slot";
                        outOrphans.push_back( orphan );
                    }
                    break;
                }
                case PREFABOP_ADD_COMPONENT:
                {
                    const TComponentTypeId tid = CComponentRegistry::ComputeTypeId( rec.componentType.C_String() );
                    if ( GUCEF_NULL == world.AddOrGetComponentRaw( target, tid ) )
                    {
                        SOrphanedOverrideRecord orphan;
                        orphan.overrideIndex = oi;
                        orphan.op = rec.op;
                        orphan.targetSlotId = rec.targetSlotId;
                        orphan.reason = "Component type not registered";
                        outOrphans.push_back( orphan );
                    }
                    break;
                }
                case PREFABOP_REMOVE_COMPONENT:
                {
                    const TComponentTypeId tid = CComponentRegistry::ComputeTypeId( rec.componentType.C_String() );
                    world.RemoveComponentRaw( target, tid );
                    break;
                }
                case PREFABOP_REMOVE_ENTITY:
                    world.DestroyEntityImmediate( target );
                    break;
                case PREFABOP_REPARENT_ENTITY:
                {
                    const SEntityId newParent = ( GUCEF_UINT32MAX == rec.secondarySlotId )
                        ? SEntityId::Invalid()
                        : LookupMappedEntity( outSlotMap, rec.secondarySlotId );
                    if ( GUCEF_UINT32MAX != rec.secondarySlotId && !newParent.IsValid() )
                    {
                        SOrphanedOverrideRecord orphan;
                        orphan.overrideIndex = oi;
                        orphan.op = rec.op;
                        orphan.targetSlotId = rec.targetSlotId;
                        orphan.reason = "Reparent destination slotId missing";
                        outOrphans.push_back( orphan );
                    }
                    else
                    {
                        world.SetParent( target, newParent );
                    }
                    break;
                }
                case PREFABOP_SET_TRANSFORM:
                {
                    const CSceneWorld::TPos3 p( rec.transformPos[ 0 ], rec.transformPos[ 1 ], rec.transformPos[ 2 ] );
                    const CSceneWorld::TQuat q = CSceneWorld::TQuat::FromXYZW(
                                                static_cast< Float32 >( rec.transformRotXYZW[ 0 ] ),
                                                static_cast< Float32 >( rec.transformRotXYZW[ 1 ] ),
                                                static_cast< Float32 >( rec.transformRotXYZW[ 2 ] ),
                                                static_cast< Float32 >( rec.transformRotXYZW[ 3 ] ) );
                    const CSceneWorld::TVec3 s( static_cast< Float32 >( rec.transformScale[ 0 ] ),
                                                static_cast< Float32 >( rec.transformScale[ 1 ] ),
                                                static_cast< Float32 >( rec.transformScale[ 2 ] ) );
                    world.SetLocalTransform( target, p, q, s );
                    break;
                }
                case PREFABOP_REPLACE_NESTED_ASSET:
                case PREFABOP_RESET_TO_BASE:
                    break;
                default:
                    break;
            }
        }
    }

    world.PropagateTransforms();
    return SCENERESULT_SUCCESS;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSceneSerializer                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CSceneSerializer::GupSceneBinaryExtension  = "gupscene";
const char* const CSceneSerializer::GupSceneJsonExtension    = "gupscene.json";
const char* const CSceneSerializer::GupPrefabBinaryExtension = "gupprefab";
const char* const CSceneSerializer::GupPrefabJsonExtension   = "gupprefab.json";

static bool
EndsWithLower( const CORE::CString& lower, const char* suffix )
{
    const CORE::CString sfx( suffix );
    if ( lower.Length() < sfx.Length() )
        return false;
    return lower.SubstrFromRange( lower.Length() - sfx.Length(), lower.Length() ) == sfx;
}

static bool
IsDataNodeContainer( const CORE::CDataNode& node )
{
    return GUCEF_DATATYPE_OBJECT == node.GetNodeType() || GUCEF_DATATYPE_ARRAY == node.GetNodeType();
}

static void
HoistJsonTopObject( const CORE::CDataNode& loaded, CORE::CDataNode& outRoot )
{
    if ( 0 == loaded.GetAttCount() && 1 == loaded.GetNrOfDirectChildNodes() )
    {
        const CORE::CDataNode* top = loaded.GetFirstChild();
        if ( GUCEF_NULL != top && top->GetName().IsNULLOrEmpty() && IsDataNodeContainer( *top ) )
        {
            outRoot = *top;
            return;
        }
    }
    outRoot = loaded;
}

bool
CSceneSerializer::IsGupSceneJsonFileName( const CORE::CString& path )
{
    if ( path.IsNULLOrEmpty() )
        return false;
    return EndsWithLower( path.Lowercase(), ".gupscene.json" );
}

bool
CSceneSerializer::IsGupSceneFileName( const CORE::CString& path )
{
    if ( path.IsNULLOrEmpty() )
        return false;
    const CORE::CString lower = path.Lowercase();
    return EndsWithLower( lower, ".gupscene.json" ) || EndsWithLower( lower, ".gupscene" );
}

CORE::CString
CSceneSerializer::StripSceneExtension( const CORE::CString& path )
{
    if ( path.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    const CORE::CString lower = path.Lowercase();
    static const char* const suffixes[] = { ".gupscene.json", ".gupscene", ".scene.json", ".scene", ".gupprefab.json", ".gupprefab", GUCEF_NULL };
    for ( size_t i = 0U; GUCEF_NULL != suffixes[ i ]; ++i )
    {
        if ( EndsWithLower( lower, suffixes[ i ] ) )
        {
            const UInt32 len = static_cast< UInt32 >( strlen( suffixes[ i ] ) );
            return path.SubstrFromRange( 0U, path.Length() - len );
        }
    }
    return path;
}

static void
WritePropertyEntriesToNode( const GUCEF::vector< SScenePropertyEntry >& entries, CORE::CDataNode* propsArray )
{
    for ( size_t i = 0U; i < entries.size(); ++i )
    {
        CORE::CDataNode* pNode = propsArray->AddChild( "Property", GUCEF_DATATYPE_OBJECT );
        pNode->SetAttribute( "name", entries[ i ].name );
        pNode->SetAttribute( "type", entries[ i ].type.IsNULLOrEmpty() ? CORE::CString( "str" ) : entries[ i ].type );
        pNode->SetAttribute( "value", entries[ i ].value );
    }
}

static void
ReadPropertyEntriesFromNode( const CORE::CDataNode* propsArray, GUCEF::vector< SScenePropertyEntry >& outEntries )
{
    if ( GUCEF_NULL == propsArray )
        return;
    const CORE::CDataNode* pNode = propsArray->GetFirstChild();
    while ( GUCEF_NULL != pNode )
    {
        const CORE::CString name = pNode->GetAttributeValue( "name" ).AsString();
        if ( !name.IsNULLOrEmpty() )
        {
            const CORE::CString type = pNode->GetAttributeValue( "type" ).AsString();
            const CORE::CString value = pNode->GetAttributeValue( "value" ).AsString();
            outEntries.push_back( SScenePropertyEntry( name, type.IsNULLOrEmpty() ? CORE::CString( "str" ) : type, value ) );
        }
        pNode = pNode->GetNext();
    }
}

bool
CSceneSerializer::SaveWorldToDataNode( const CSceneWorld& world, CORE::CDataNode& outRoot )
{
    outRoot.Clear();
    outRoot.SetName( "SceneWorld" );
    outRoot.SetNodeType( GUCEF_DATATYPE_OBJECT );
    outRoot.SetAttribute( "format", CORE::CString( "gupscene" ) );
    outRoot.SetAttribute( "version", CORE::CVariant( GupSceneSchemaVersion ) );
    outRoot.SetAttribute( "name", world.GetWorldName() );
    if ( !world.GetTargetLine().IsNULLOrEmpty() )
        outRoot.SetAttribute( "targetLine", world.GetTargetLine() );
    outRoot.SetAttribute( "tickCount", CORE::CVariant( world.GetTickCount() ) );
    outRoot.SetAttribute( "rngState", CORE::CVariant( world.GetRngState() ) );
    outRoot.SetAttribute( "nextSpawnSeq", CORE::CVariant( world.GetNextSpawnSeq() ) );
    outRoot.SetAttribute( "nextGuidSeed", CORE::CVariant( world.GetNextGuidSeed() ) );

    const GUCEF::vector< SScenePropertyEntry >& sceneProps = world.GetSceneProperties();
    if ( !sceneProps.empty() )
    {
        CORE::CDataNode* scenePropsNode = outRoot.AddChild( "SceneProperties", GUCEF_DATATYPE_ARRAY );
        WritePropertyEntriesToNode( sceneProps, scenePropsNode );
    }

    CORE::CDataNode* entitiesNode = outRoot.AddChild( "Entities", GUCEF_DATATYPE_ARRAY );
    GUCEF::vector< SEntityId > alive;
    world.GetAliveEntities( alive );

    const CComponentRegistry& reg = world.GetComponentRegistry();
    for ( size_t i = 0U; i < alive.size(); ++i )
    {
        const SEntityId id = alive[ i ];
        CORE::CDataNode* eNode = entitiesNode->AddChild( "Entity", GUCEF_DATATYPE_OBJECT );
        eNode->SetAttribute( "guid", world.GetEntityGuid( id ).ToHexString() );
        eNode->SetAttribute( "lifecycle", CORE::CVariant( static_cast< UInt32 >( world.GetLifecycle( id ) ) ) );

        const SEntityId parent = world.GetParent( id );
        if ( parent.IsValid() )
            eNode->SetAttribute( "parentGuid", world.GetEntityGuid( parent ).ToHexString() );

        const CORE::CString& socketName = world.GetTransforms().GetNode( id.index ).socketName;
        if ( !socketName.IsNULLOrEmpty() )
            eNode->SetAttribute( "socketName", socketName );

        const CSceneWorld::TTransformData& td = world.GetTransforms().GetTransform( id.index );
        CORE::CDataNode* tNode = eNode->AddChild( "Transform", GUCEF_DATATYPE_OBJECT );
        tNode->SetAttribute( "px", CORE::CVariant( td.localPos.x ) );
        tNode->SetAttribute( "py", CORE::CVariant( td.localPos.y ) );
        tNode->SetAttribute( "pz", CORE::CVariant( td.localPos.z ) );
        tNode->SetAttribute( "rx", CORE::CVariant( td.localRot.x ) );
        tNode->SetAttribute( "ry", CORE::CVariant( td.localRot.y ) );
        tNode->SetAttribute( "rz", CORE::CVariant( td.localRot.z ) );
        tNode->SetAttribute( "rw", CORE::CVariant( td.localRot.w ) );
        tNode->SetAttribute( "sx", CORE::CVariant( td.localScale.x ) );
        tNode->SetAttribute( "sy", CORE::CVariant( td.localScale.y ) );
        tNode->SetAttribute( "sz", CORE::CVariant( td.localScale.z ) );

        const SNameTagComponent* nameTag = world.GetComponent< SNameTagComponent >( id, "NameTag" );
        if ( GUCEF_NULL != nameTag )
        {
            if ( !nameTag->name.IsNULLOrEmpty() )
                eNode->SetAttribute( "name", nameTag->name );
            if ( !nameTag->tag.IsNULLOrEmpty() )
                eNode->SetAttribute( "tag", nameTag->tag );
        }

        CORE::CDataNode* compsNode = eNode->AddChild( "Components", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 ti = 0U; ti < reg.GetRegisteredTypeCount(); ++ti )
        {
            const SComponentTypeDesc* desc = reg.GetTypeAt( ti );
            if ( GUCEF_NULL == desc || 0U == ( desc->flags & COMPONENTFLAG_SERIALIZABLE ) )
                continue;
            const void* mem = world.GetComponentRaw( id, desc->typeId );
            if ( GUCEF_NULL == mem )
                continue;

            CORE::CDataNode* cNode = compsNode->AddChild( "Component", GUCEF_DATATYPE_OBJECT );
            cNode->SetAttribute( "type", desc->name );

            if ( desc->name == "RenderableRef" )
            {
                const SRenderableRefComponent* r = static_cast< const SRenderableRefComponent* >( mem );
                if ( !r->meshAsset.assetId.IsNULLOrEmpty() )
                    cNode->SetAttribute( "meshAssetId", r->meshAsset.assetId );
                cNode->SetAttribute( "meshRevision", CORE::CVariant( r->meshAsset.revision ) );
                cNode->SetAttribute( "renderingDistance", CORE::CVariant( r->renderingDistance ) );
                cNode->SetAttribute( "visible", CORE::CVariant( r->visible ) );
                cNode->SetAttribute( "castShadows", CORE::CVariant( r->castShadows ) );
                cNode->SetAttribute( "isSkinned", CORE::CVariant( r->isSkinned ) );
                cNode->SetAttribute( "isStatic", CORE::CVariant( r->isStatic ) );
                cNode->SetAttribute( "receivesDecals", CORE::CVariant( r->receivesDecals ) );
                if ( !r->materialOverrides.empty() )
                {
                    CORE::CDataNode* matsNode = cNode->AddChild( "materialOverrides", GUCEF_DATATYPE_ARRAY );
                    for ( size_t mi = 0U; mi < r->materialOverrides.size(); ++mi )
                        matsNode->AddValueAsChild( CORE::CVariant( r->materialOverrides[ mi ] ) );
                }
            }
            else if ( desc->name == "Light" )
            {
                const SLightComponent* l = static_cast< const SLightComponent* >( mem );
                cNode->SetAttribute( "lightType", CORE::CVariant( l->lightType ) );
                cNode->SetAttribute( "cr", CORE::CVariant( l->color[ 0 ] ) );
                cNode->SetAttribute( "cg", CORE::CVariant( l->color[ 1 ] ) );
                cNode->SetAttribute( "cb", CORE::CVariant( l->color[ 2 ] ) );
                cNode->SetAttribute( "intensity", CORE::CVariant( l->intensity ) );
                cNode->SetAttribute( "range", CORE::CVariant( l->range ) );
                cNode->SetAttribute( "innerAngleDeg", CORE::CVariant( l->innerAngleDeg ) );
                cNode->SetAttribute( "outerAngleDeg", CORE::CVariant( l->outerAngleDeg ) );
                cNode->SetAttribute( "attenuationConst", CORE::CVariant( l->attenuationConst ) );
                cNode->SetAttribute( "attenuationLinear", CORE::CVariant( l->attenuationLinear ) );
                cNode->SetAttribute( "attenuationQuad", CORE::CVariant( l->attenuationQuad ) );
                cNode->SetAttribute( "rectWidth", CORE::CVariant( l->rectSize[ 0 ] ) );
                cNode->SetAttribute( "rectHeight", CORE::CVariant( l->rectSize[ 1 ] ) );
                cNode->SetAttribute( "castShadows", CORE::CVariant( l->castShadows ) );
                if ( !l->lightProfile.IsNULLOrEmpty() )
                    cNode->SetAttribute( "lightProfile", l->lightProfile );
            }
            else if ( desc->name == "PropertyBag" )
            {
                const SPropertyBagComponent* bag = static_cast< const SPropertyBagComponent* >( mem );
                if ( !bag->entries.empty() )
                {
                    CORE::CDataNode* propsNode = cNode->AddChild( "properties", GUCEF_DATATYPE_ARRAY );
                    WritePropertyEntriesToNode( bag->entries, propsNode );
                }
            }
            else
            {
                for ( size_t fi = 0U; fi < desc->fields.size(); ++fi )
                {
                    const SComponentFieldDesc& fd = desc->fields[ fi ];
                    const UInt8* ptr = static_cast< const UInt8* >( mem ) + fd.byteOffset;
                    switch ( fd.fieldType )
                    {
                        case SCENEFIELD_BOOL:    cNode->SetAttribute( fd.name, CORE::CVariant( *reinterpret_cast< const bool* >( ptr ) ) ); break;
                        case SCENEFIELD_INT32:   cNode->SetAttribute( fd.name, CORE::CVariant( *reinterpret_cast< const Int32* >( ptr ) ) ); break;
                        case SCENEFIELD_UINT32:  cNode->SetAttribute( fd.name, CORE::CVariant( *reinterpret_cast< const UInt32* >( ptr ) ) ); break;
                        case SCENEFIELD_INT64:   cNode->SetAttribute( fd.name, CORE::CVariant( *reinterpret_cast< const Int64* >( ptr ) ) ); break;
                        case SCENEFIELD_UINT64:  cNode->SetAttribute( fd.name, CORE::CVariant( *reinterpret_cast< const UInt64* >( ptr ) ) ); break;
                        case SCENEFIELD_FLOAT32: cNode->SetAttribute( fd.name, CORE::CVariant( *reinterpret_cast< const Float32* >( ptr ) ) ); break;
                        case SCENEFIELD_FLOAT64: cNode->SetAttribute( fd.name, CORE::CVariant( *reinterpret_cast< const Float64* >( ptr ) ) ); break;
                        case SCENEFIELD_STRING:  cNode->SetAttribute( fd.name, *reinterpret_cast< const CORE::CString* >( ptr ) ); break;
                        case SCENEFIELD_ENTITY_REF: cNode->SetAttribute( fd.name, CORE::CVariant( reinterpret_cast< const SEntityId* >( ptr )->ToPackedUInt64() ) ); break;
                        default:
                        {
                            CORE::CDataNode fNode;
                            if ( reg.ReadFieldToNode( desc->typeId, mem, fd.name.C_String(), fNode ) )
                                cNode->AddChild( fNode );
                            break;
                        }
                    }
                }
            }
        }
    }
    return true;
}

bool
CSceneSerializer::LoadWorldFromDataNode( CSceneWorld& world, const CORE::CDataNode& inRoot )
{
    world.ClearAllEntities();
    const CORE::CString worldName = inRoot.GetAttributeValue( "name" ).AsString();
    if ( !worldName.IsNULLOrEmpty() )
        world.SetWorldName( worldName );
    const CORE::CString targetLine = inRoot.GetAttributeValue( "targetLine" ).AsString();
    if ( !targetLine.IsNULLOrEmpty() )
        world.SetTargetLine( targetLine );
    world.SetTickCount( inRoot.GetAttributeValue( "tickCount" ).AsUInt64() );
    const UInt64 rng = inRoot.GetAttributeValue( "rngState" ).AsUInt64();
    if ( rng != 0ULL )
        world.SetRngState( rng );
    const UInt64 nextSpawnSeq = inRoot.GetAttributeValue( "nextSpawnSeq" ).AsUInt64();
    const UInt64 nextGuidSeed = inRoot.GetAttributeValue( "nextGuidSeed" ).AsUInt64();
    world.SetNextSpawnSeq( 1ULL );
    if ( nextGuidSeed != 0ULL )
        world.SetNextGuidSeed( nextGuidSeed );

    const CORE::CDataNode* scenePropsNode = inRoot.FindChild( "SceneProperties" );
    if ( GUCEF_NULL != scenePropsNode )
    {
        GUCEF::vector< SScenePropertyEntry > entries;
        ReadPropertyEntriesFromNode( scenePropsNode, entries );
        for ( size_t i = 0U; i < entries.size(); ++i )
            world.SetSceneProperty( entries[ i ].name, entries[ i ].value, entries[ i ].type );
    }

    const CORE::CDataNode* entitiesNode = inRoot.FindChild( "Entities" );
    if ( GUCEF_NULL == entitiesNode )
    {
        if ( nextSpawnSeq != 0ULL )
            world.SetNextSpawnSeq( nextSpawnSeq );
        return true;
    }

    GUCEF::vector< SEntityId > createdIds;
    GUCEF::vector< CORE::CString > parentGuids;
    GUCEF::vector< CORE::CString > socketNames;

    const CComponentRegistry& reg = world.GetComponentRegistry();
    const CORE::CDataNode* eNode = entitiesNode->GetFirstChild();
    while ( GUCEF_NULL != eNode )
    {
        SEntityGuid guid;
        guid.FromHexString( eNode->GetAttributeValue( "guid" ).AsString() );
        const SEntityId id = world.CreateEntity( guid );
        const UInt32 lc = eNode->GetAttributeValue( "lifecycle" ).AsUInt32();
        if ( static_cast< UInt32 >( ENTITYLIFECYCLE_ACTIVE ) == lc )
            world.ActivateEntity( id );
        else if ( static_cast< UInt32 >( ENTITYLIFECYCLE_DORMANT ) == lc )
            world.SetEntityDormant( id );

        createdIds.push_back( id );
        parentGuids.push_back( eNode->GetAttributeValue( "parentGuid" ).AsString() );
        socketNames.push_back( eNode->GetAttributeValue( "socketName" ).AsString() );

        const CORE::CDataNode* tNode = eNode->FindChild( "Transform" );
        if ( GUCEF_NULL != tNode )
        {
            const CSceneWorld::TPos3 p( tNode->GetAttributeValue( "px" ).AsFloat64(),
                                        tNode->GetAttributeValue( "py" ).AsFloat64(),
                                        tNode->GetAttributeValue( "pz" ).AsFloat64() );
            const CSceneWorld::TQuat r = CSceneWorld::TQuat::FromXYZW(
                                        tNode->GetAttributeValue( "rx" ).AsFloat32(),
                                        tNode->GetAttributeValue( "ry" ).AsFloat32(),
                                        tNode->GetAttributeValue( "rz" ).AsFloat32(),
                                        tNode->GetAttributeValue( "rw" ).AsFloat32() );
            const CSceneWorld::TVec3 s( tNode->GetAttributeValue( "sx" ).AsFloat32(),
                                        tNode->GetAttributeValue( "sy" ).AsFloat32(),
                                        tNode->GetAttributeValue( "sz" ).AsFloat32() );
            world.SetLocalTransform( id, p, r, s );
        }

        const CORE::CString eName = eNode->GetAttributeValue( "name" ).AsString();
        const CORE::CString eTag = eNode->GetAttributeValue( "tag" ).AsString();
        if ( !eName.IsNULLOrEmpty() || !eTag.IsNULLOrEmpty() )
        {
            SNameTagComponent* nt = world.AddOrGetComponent< SNameTagComponent >( id, "NameTag" );
            if ( GUCEF_NULL != nt )
            {
                nt->name = eName;
                nt->tag = eTag;
            }
        }

        const CORE::CDataNode* compsNode = eNode->FindChild( "Components" );
        if ( GUCEF_NULL != compsNode )
        {
            const CORE::CDataNode* cNode = compsNode->GetFirstChild();
            while ( GUCEF_NULL != cNode )
            {
                const CORE::CString typeName = cNode->GetAttributeValue( "type" ).AsString();
                const TComponentTypeId tid = CComponentRegistry::ComputeTypeId( typeName.C_String() );
                void* mem = world.AddOrGetComponentRaw( id, tid );
                if ( GUCEF_NULL != mem )
                {
                    if ( typeName == "RenderableRef" )
                    {
                        SRenderableRefComponent* r = static_cast< SRenderableRefComponent* >( mem );
                        r->meshAsset.assetId = cNode->GetAttributeValue( "meshAssetId" ).AsString();
                        r->meshAsset.revision = cNode->GetAttributeValue( "meshRevision" ).AsUInt32();
                        r->renderingDistance = cNode->GetAttributeValue( "renderingDistance" ).AsFloat32();
                        if ( cNode->IsAttribute( "visible" ) )
                            r->visible = cNode->GetAttributeValue( "visible" ).AsBool();
                        if ( cNode->IsAttribute( "castShadows" ) )
                            r->castShadows = cNode->GetAttributeValue( "castShadows" ).AsBool();
                        if ( cNode->IsAttribute( "isSkinned" ) )
                            r->isSkinned = cNode->GetAttributeValue( "isSkinned" ).AsBool();
                        if ( cNode->IsAttribute( "isStatic" ) )
                            r->isStatic = cNode->GetAttributeValue( "isStatic" ).AsBool();
                        if ( cNode->IsAttribute( "receivesDecals" ) )
                            r->receivesDecals = cNode->GetAttributeValue( "receivesDecals" ).AsBool();
                        r->materialOverrides.clear();
                        const CORE::CDataNode* matsNode = cNode->FindChild( "materialOverrides" );
                        if ( GUCEF_NULL != matsNode )
                        {
                            const CORE::CDataNode* mChild = matsNode->GetFirstChild();
                            while ( GUCEF_NULL != mChild )
                            {
                                r->materialOverrides.push_back( mChild->GetValue().AsString() );
                                mChild = mChild->GetNext();
                            }
                        }
                    }
                    else if ( typeName == "Light" )
                    {
                        SLightComponent* l = static_cast< SLightComponent* >( mem );
                        if ( cNode->IsAttribute( "lightType" ) )
                            l->lightType = cNode->GetAttributeValue( "lightType" ).AsUInt32();
                        if ( cNode->IsAttribute( "cr" ) )
                            l->color[ 0 ] = cNode->GetAttributeValue( "cr" ).AsFloat32();
                        if ( cNode->IsAttribute( "cg" ) )
                            l->color[ 1 ] = cNode->GetAttributeValue( "cg" ).AsFloat32();
                        if ( cNode->IsAttribute( "cb" ) )
                            l->color[ 2 ] = cNode->GetAttributeValue( "cb" ).AsFloat32();
                        if ( cNode->IsAttribute( "intensity" ) )
                            l->intensity = cNode->GetAttributeValue( "intensity" ).AsFloat32();
                        if ( cNode->IsAttribute( "range" ) )
                            l->range = cNode->GetAttributeValue( "range" ).AsFloat32();
                        if ( cNode->IsAttribute( "innerAngleDeg" ) )
                            l->innerAngleDeg = cNode->GetAttributeValue( "innerAngleDeg" ).AsFloat32();
                        if ( cNode->IsAttribute( "outerAngleDeg" ) )
                            l->outerAngleDeg = cNode->GetAttributeValue( "outerAngleDeg" ).AsFloat32();
                        if ( cNode->IsAttribute( "attenuationConst" ) )
                            l->attenuationConst = cNode->GetAttributeValue( "attenuationConst" ).AsFloat32();
                        if ( cNode->IsAttribute( "attenuationLinear" ) )
                            l->attenuationLinear = cNode->GetAttributeValue( "attenuationLinear" ).AsFloat32();
                        if ( cNode->IsAttribute( "attenuationQuad" ) )
                            l->attenuationQuad = cNode->GetAttributeValue( "attenuationQuad" ).AsFloat32();
                        if ( cNode->IsAttribute( "rectWidth" ) )
                            l->rectSize[ 0 ] = cNode->GetAttributeValue( "rectWidth" ).AsFloat32();
                        if ( cNode->IsAttribute( "rectHeight" ) )
                            l->rectSize[ 1 ] = cNode->GetAttributeValue( "rectHeight" ).AsFloat32();
                        if ( cNode->IsAttribute( "castShadows" ) )
                            l->castShadows = cNode->GetAttributeValue( "castShadows" ).AsBool();
                        if ( cNode->IsAttribute( "lightProfile" ) )
                            l->lightProfile = cNode->GetAttributeValue( "lightProfile" ).AsString();
                    }
                    else if ( typeName == "PropertyBag" )
                    {
                        SPropertyBagComponent* bag = static_cast< SPropertyBagComponent* >( mem );
                        bag->entries.clear();
                        ReadPropertyEntriesFromNode( cNode->FindChild( "properties" ), bag->entries );
                    }
                    else
                    {
                        const SComponentTypeDesc* desc = reg.FindById( tid );
                        if ( GUCEF_NULL != desc )
                        {
                            for ( size_t fi = 0U; fi < desc->fields.size(); ++fi )
                            {
                                const SComponentFieldDesc& fd = desc->fields[ fi ];
                                if ( cNode->IsAttribute( fd.name ) )
                                {
                                    CORE::CDataNode tmp( fd.name );
                                    tmp.SetValue( cNode->GetAttributeValue( fd.name ) );
                                    reg.WriteFieldFromNode( tid, mem, fd.name.C_String(), tmp );
                                }
                            }
                        }
                        const CORE::CDataNode* fNode = cNode->GetFirstChild();
                        while ( GUCEF_NULL != fNode )
                        {
                            reg.WriteFieldFromNode( tid, mem, fNode->GetName().C_String(), *fNode );
                            fNode = fNode->GetNext();
                        }
                    }
                }
                cNode = cNode->GetNext();
            }
        }
        eNode = eNode->GetNext();
    }

    /* Second pass: restore parent links by persistent GUID */
    for ( size_t i = 0U; i < createdIds.size(); ++i )
    {
        if ( !parentGuids[ i ].IsNULLOrEmpty() )
        {
            SEntityGuid pGuid;
            if ( pGuid.FromHexString( parentGuids[ i ] ) )
            {
                const SEntityId pId = world.FindEntityByGuid( pGuid );
                if ( pId.IsValid() )
                    world.SetParent( createdIds[ i ], pId, socketNames[ i ] );
            }
        }
    }

    if ( nextSpawnSeq != 0ULL )
        world.SetNextSpawnSeq( nextSpawnSeq );
    if ( nextGuidSeed != 0ULL )
        world.SetNextGuidSeed( nextGuidSeed );
    world.PropagateTransforms();
    return true;
}

bool
CSceneSerializer::SaveWorldToGupSceneJson( const CSceneWorld& world, CORE::CDynamicBuffer& outBuffer )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) || codec.IsNULL() )
        return false;
    CORE::CDataNode doc;
    if ( !SaveWorldToDataNode( world, doc ) )
        return false;
    outBuffer.Clear();
    CORE::CDynamicBufferAccess access( outBuffer );
    return codec->StoreDataTree( &doc, &access );
}

bool
CSceneSerializer::LoadWorldFromGupSceneBuffer( CSceneWorld& world, const CORE::CDynamicBuffer& inBuffer, const CORE::CString& fileNameHint )
{
    const UInt32 dataSize = inBuffer.GetDataSize();
    if ( dataSize == 0U )
        return false;

    bool tryBinary = false;
    if ( dataSize >= 4U )
    {
        const UInt8* bytes = static_cast< const UInt8* >( inBuffer.GetConstBufferPtr() );
        const UInt32 magicLE = static_cast< UInt32 >( bytes[ 0 ] ) |
                               ( static_cast< UInt32 >( bytes[ 1 ] ) << 8 ) |
                               ( static_cast< UInt32 >( bytes[ 2 ] ) << 16 ) |
                               ( static_cast< UInt32 >( bytes[ 3 ] ) << 24 );
        if ( magicLE == BinarySnapshotMagic )
            tryBinary = true;
    }
    if ( tryBinary )
        return LoadWorldFromBinary( world, inBuffer );

    CORE::CString codecName = "json";
    if ( !fileNameHint.IsNULLOrEmpty() )
    {
        const CORE::CString lower = fileNameHint.Lowercase();
        if ( EndsWithLower( lower, ".gupscene" ) && !EndsWithLower( lower, ".gupscene.json" ) )
            return LoadWorldFromBinary( world, inBuffer );
    }

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
        return false;

    CORE::CDynamicBufferAccess access( inBuffer );
    CORE::CDataNode loaded;
    if ( !codec->BuildDataTree( &loaded, &access ) )
        return false;

    CORE::CDataNode root;
    HoistJsonTopObject( loaded, root );
    return LoadWorldFromDataNode( world, root );
}

bool
CSceneSerializer::SaveWorldToBinary( const CSceneWorld& world, CORE::CDynamicBuffer& outBuffer )
{
    outBuffer.Clear();
    CORE::CBinaryWireWriter w( outBuffer );
    w.WriteFixed32( BinarySnapshotMagic );
    w.WriteFixed32( BinarySnapshotVersion );
    w.WriteUInt8( 0U ); /* kind 0 = CSceneWorld (F32, F64) */
    w.WriteFixed64( world.GetTickCount() );
    w.WriteFixed64( world.GetRngState() );
    w.WriteFixed64( world.GetNextSpawnSeq() );
    w.WriteFixed64( world.GetNextGuidSeed() );

    const CSceneWorld::TPos3& orig = world.GetOriginOffset();
    w.WriteFloat64( orig.x );
    w.WriteFloat64( orig.y );
    w.WriteFloat64( orig.z );

    /* V2 header metadata */
    w.WriteString( world.GetWorldName() );
    w.WriteString( world.GetTargetLine() );
    const GUCEF::vector< SScenePropertyEntry >& sceneProps = world.GetSceneProperties();
    w.WriteVarUInt32( static_cast< UInt32 >( sceneProps.size() ) );
    for ( size_t spi = 0U; spi < sceneProps.size(); ++spi )
    {
        w.WriteString( sceneProps[ spi ].name );
        w.WriteString( sceneProps[ spi ].type );
        w.WriteString( sceneProps[ spi ].value );
    }

    GUCEF::vector< SEntityId > alive;
    world.GetAliveEntities( alive );
    w.WriteVarUInt32( static_cast< UInt32 >( alive.size() ) );

    const CComponentRegistry& reg = world.GetComponentRegistry();
    for ( size_t i = 0U; i < alive.size(); ++i )
    {
        const SEntityId id = alive[ i ];
        const SEntityGuid guid = world.GetEntityGuid( id );
        w.WriteFixed64( guid.high );
        w.WriteFixed64( guid.low );
        w.WriteUInt8( static_cast< UInt8 >( world.GetLifecycle( id ) ) );

        const SEntityId parent = world.GetParent( id );
        const SEntityGuid pGuid = parent.IsValid() ? world.GetEntityGuid( parent ) : SEntityGuid::Invalid();
        w.WriteFixed64( pGuid.high );
        w.WriteFixed64( pGuid.low );
        w.WriteString( world.GetTransforms().GetNode( id.index ).socketName );

        const CSceneWorld::TTransformData& td = world.GetTransforms().GetTransform( id.index );
        w.WriteFloat64( td.localPos.x );
        w.WriteFloat64( td.localPos.y );
        w.WriteFloat64( td.localPos.z );
        w.WriteFloat32( td.localRot.x );
        w.WriteFloat32( td.localRot.y );
        w.WriteFloat32( td.localRot.z );
        w.WriteFloat32( td.localRot.w );
        w.WriteFloat32( td.localScale.x );
        w.WriteFloat32( td.localScale.y );
        w.WriteFloat32( td.localScale.z );

        /* Write serializable sparse/hot components count + raw payload for POD or reflected string fields */
        UInt32 compCount = 0U;
        for ( UInt32 ti = 0U; ti < reg.GetRegisteredTypeCount(); ++ti )
        {
            const SComponentTypeDesc* desc = reg.GetTypeAt( ti );
            if ( GUCEF_NULL != desc && ( desc->flags & COMPONENTFLAG_SERIALIZABLE ) && world.HasComponentRaw( id, desc->typeId ) )
                ++compCount;
        }
        w.WriteVarUInt32( compCount );

        for ( UInt32 ti = 0U; ti < reg.GetRegisteredTypeCount(); ++ti )
        {
            const SComponentTypeDesc* desc = reg.GetTypeAt( ti );
            if ( GUCEF_NULL == desc || 0U == ( desc->flags & COMPONENTFLAG_SERIALIZABLE ) )
                continue;
            const void* mem = world.GetComponentRaw( id, desc->typeId );
            if ( GUCEF_NULL == mem )
                continue;

            w.WriteFixed32( desc->typeId );
            if ( desc->name == "RenderableRef" )
            {
                const SRenderableRefComponent* r = static_cast< const SRenderableRefComponent* >( mem );
                w.WriteUInt8( 2U ); /* RenderableRef custom binary */
                w.WriteString( r->meshAsset.assetId );
                w.WriteVarUInt32( r->meshAsset.revision );
                w.WriteFloat32( r->renderingDistance );
                w.WriteBool( r->visible );
                w.WriteBool( r->castShadows );
                w.WriteBool( r->isSkinned );
                w.WriteBool( r->isStatic );
                w.WriteBool( r->receivesDecals );
                w.WriteVarUInt32( static_cast< UInt32 >( r->materialOverrides.size() ) );
                for ( size_t mi = 0U; mi < r->materialOverrides.size(); ++mi )
                    w.WriteString( r->materialOverrides[ mi ] );
            }
            else if ( desc->name == "Light" )
            {
                const SLightComponent* l = static_cast< const SLightComponent* >( mem );
                w.WriteUInt8( 3U ); /* Light custom binary */
                w.WriteVarUInt32( l->lightType );
                w.WriteFloat32( l->color[ 0 ] );
                w.WriteFloat32( l->color[ 1 ] );
                w.WriteFloat32( l->color[ 2 ] );
                w.WriteFloat32( l->intensity );
                w.WriteFloat32( l->range );
                w.WriteFloat32( l->innerAngleDeg );
                w.WriteFloat32( l->outerAngleDeg );
                w.WriteFloat32( l->attenuationConst );
                w.WriteFloat32( l->attenuationLinear );
                w.WriteFloat32( l->attenuationQuad );
                w.WriteFloat32( l->rectSize[ 0 ] );
                w.WriteFloat32( l->rectSize[ 1 ] );
                w.WriteBool( l->castShadows );
                w.WriteString( l->lightProfile );
            }
            else if ( desc->name == "PropertyBag" )
            {
                const SPropertyBagComponent* bag = static_cast< const SPropertyBagComponent* >( mem );
                w.WriteUInt8( 4U ); /* PropertyBag custom binary */
                w.WriteVarUInt32( static_cast< UInt32 >( bag->entries.size() ) );
                for ( size_t pi = 0U; pi < bag->entries.size(); ++pi )
                {
                    w.WriteString( bag->entries[ pi ].name );
                    w.WriteString( bag->entries[ pi ].type );
                    w.WriteString( bag->entries[ pi ].value );
                }
            }
            else if ( GUCEF_NULL == desc->constructFn && GUCEF_NULL == desc->destructFn )
            {
                w.WriteUInt8( 0U ); /* raw POD blob */
                w.WriteSizedBytes( mem, desc->byteSize );
            }
            else
            {
                w.WriteUInt8( 1U ); /* field-by-field */
                w.WriteVarUInt32( static_cast< UInt32 >( desc->fields.size() ) );
                for ( size_t fi = 0U; fi < desc->fields.size(); ++fi )
                {
                    const SComponentFieldDesc& fd = desc->fields[ fi ];
                    const UInt8* ptr = static_cast< const UInt8* >( mem ) + fd.byteOffset;
                    w.WriteString( fd.name );
                    w.WriteUInt8( static_cast< UInt8 >( fd.fieldType ) );
                    switch ( fd.fieldType )
                    {
                        case SCENEFIELD_BOOL:    w.WriteBool( *reinterpret_cast< const bool* >( ptr ) ); break;
                        case SCENEFIELD_INT32:   w.WriteVarInt32( *reinterpret_cast< const Int32* >( ptr ) ); break;
                        case SCENEFIELD_UINT32:  w.WriteVarUInt32( *reinterpret_cast< const UInt32* >( ptr ) ); break;
                        case SCENEFIELD_INT64:   w.WriteVarInt64( *reinterpret_cast< const Int64* >( ptr ) ); break;
                        case SCENEFIELD_UINT64:  w.WriteFixed64( *reinterpret_cast< const UInt64* >( ptr ) ); break;
                        case SCENEFIELD_FLOAT32: w.WriteFloat32( *reinterpret_cast< const Float32* >( ptr ) ); break;
                        case SCENEFIELD_FLOAT64: w.WriteFloat64( *reinterpret_cast< const Float64* >( ptr ) ); break;
                        case SCENEFIELD_STRING:  w.WriteString( *reinterpret_cast< const CORE::CString* >( ptr ) ); break;
                        case SCENEFIELD_ENTITY_REF: w.WriteFixed64( reinterpret_cast< const SEntityId* >( ptr )->ToPackedUInt64() ); break;
                        default: break;
                    }
                }
            }
        }
    }

    return !w.HasFailed();
}

bool
CSceneSerializer::LoadWorldFromBinary( CSceneWorld& world, const CORE::CDynamicBuffer& inBuffer )
{
    CORE::CBinaryWireReader r( inBuffer );
    UInt32 magic = 0U, version = 0U;
    UInt8 kind = 0U;
    if ( !r.ReadFixed32( magic ) || magic != BinarySnapshotMagic )
        return false;
    if ( !r.ReadFixed32( version ) || ( version != BinarySnapshotVersion && version != BinarySnapshotVersionV1 ) )
        return false;
    if ( !r.ReadUInt8( kind ) || kind != 0U )
        return false;

    UInt64 tickCount = 0ULL, rngState = 0ULL, nextSpawnSeq = 0ULL, nextGuidSeed = 0ULL;
    Float64 ox = 0.0, oy = 0.0, oz = 0.0;
    if ( !r.ReadFixed64( tickCount ) || !r.ReadFixed64( rngState ) ||
         !r.ReadFixed64( nextSpawnSeq ) || !r.ReadFixed64( nextGuidSeed ) ||
         !r.ReadFloat64( ox ) || !r.ReadFloat64( oy ) || !r.ReadFloat64( oz ) )
        return false;

    CORE::CString worldName;
    CORE::CString targetLine;
    GUCEF::vector< SScenePropertyEntry > sceneProps;
    if ( version >= 2U )
    {
        if ( !r.ReadString( worldName ) || !r.ReadString( targetLine ) )
            return false;
        UInt32 spCount = 0U;
        if ( !r.ReadVarUInt32( spCount ) )
            return false;
        for ( UInt32 spi = 0U; spi < spCount; ++spi )
        {
            SScenePropertyEntry entry;
            if ( !r.ReadString( entry.name ) || !r.ReadString( entry.type ) || !r.ReadString( entry.value ) )
                return false;
            sceneProps.push_back( entry );
        }
    }

    UInt32 entityCount = 0U;
    if ( !r.ReadVarUInt32( entityCount ) )
        return false;

    world.ClearAllEntities();
    if ( !worldName.IsNULLOrEmpty() )
        world.SetWorldName( worldName );
    if ( !targetLine.IsNULLOrEmpty() )
        world.SetTargetLine( targetLine );
    for ( size_t spi = 0U; spi < sceneProps.size(); ++spi )
        world.SetSceneProperty( sceneProps[ spi ].name, sceneProps[ spi ].value, sceneProps[ spi ].type );
    world.SetTickCount( tickCount );
    world.SetRngState( rngState );
    world.SetNextSpawnSeq( 1ULL );
    world.SetNextGuidSeed( nextGuidSeed );

    GUCEF::vector< SEntityId > createdIds;
    GUCEF::vector< SEntityGuid > parentGuids;
    GUCEF::vector< CORE::CString > socketNames;

    const CComponentRegistry& reg = world.GetComponentRegistry();
    for ( UInt32 i = 0U; i < entityCount; ++i )
    {
        SEntityGuid guid, pGuid;
        UInt8 lc = 0U;
        CORE::CString socketName;
        if ( !r.ReadFixed64( guid.high ) || !r.ReadFixed64( guid.low ) || !r.ReadUInt8( lc ) ||
             !r.ReadFixed64( pGuid.high ) || !r.ReadFixed64( pGuid.low ) || !r.ReadString( socketName ) )
            return false;

        Float64 px = 0.0, py = 0.0, pz = 0.0;
        Float32 rx = 0.0f, ry = 0.0f, rz = 0.0f, rw = 1.0f;
        Float32 sx = 1.0f, sy = 1.0f, sz = 1.0f;
        if ( !r.ReadFloat64( px ) || !r.ReadFloat64( py ) || !r.ReadFloat64( pz ) ||
             !r.ReadFloat32( rx ) || !r.ReadFloat32( ry ) || !r.ReadFloat32( rz ) || !r.ReadFloat32( rw ) ||
             !r.ReadFloat32( sx ) || !r.ReadFloat32( sy ) || !r.ReadFloat32( sz ) )
            return false;

        const SEntityId id = world.CreateEntity( guid );
        if ( static_cast< UInt8 >( ENTITYLIFECYCLE_ACTIVE ) == lc )
            world.ActivateEntity( id );
        else if ( static_cast< UInt8 >( ENTITYLIFECYCLE_DORMANT ) == lc )
            world.SetEntityDormant( id );

        world.SetLocalTransform( id, CSceneWorld::TPos3( px, py, pz ),
                                     CSceneWorld::TQuat::FromXYZW( rx, ry, rz, rw ),
                                     CSceneWorld::TVec3( sx, sy, sz ) );

        createdIds.push_back( id );
        parentGuids.push_back( pGuid );
        socketNames.push_back( socketName );

        UInt32 compCount = 0U;
        if ( !r.ReadVarUInt32( compCount ) )
            return false;

        for ( UInt32 ci = 0U; ci < compCount; ++ci )
        {
            UInt32 typeId = 0U;
            UInt8 encMode = 0U;
            if ( !r.ReadFixed32( typeId ) || !r.ReadUInt8( encMode ) )
                return false;

            const SComponentTypeDesc* desc = reg.FindById( typeId );
            void* mem = GUCEF_NULL != desc ? world.AddOrGetComponentRaw( id, typeId ) : GUCEF_NULL;

            if ( 0U == encMode )
            {
                const UInt8* rawPtr = GUCEF_NULL;
                UInt32 rawSize = 0U;
                if ( !r.ReadSizedBytes( rawPtr, rawSize ) )
                    return false;
                if ( GUCEF_NULL != mem && GUCEF_NULL != desc && rawSize == desc->byteSize )
                    memcpy( mem, rawPtr, rawSize );
            }
            else if ( 2U == encMode )
            {
                CORE::CString meshId;
                UInt32 rev = 0U, matCount = 0U;
                Float32 rdist = 0.0f;
                bool vis = true, cs = true, sk = false, st = false, rd = true;
                if ( !r.ReadString( meshId ) || !r.ReadVarUInt32( rev ) || !r.ReadFloat32( rdist ) ||
                     !r.ReadBool( vis ) || !r.ReadBool( cs ) || !r.ReadBool( sk ) ||
                     !r.ReadBool( st ) || !r.ReadBool( rd ) || !r.ReadVarUInt32( matCount ) )
                    return false;
                SRenderableRefComponent* rc = ( GUCEF_NULL != mem && GUCEF_NULL != desc && desc->name == "RenderableRef" )
                    ? static_cast< SRenderableRefComponent* >( mem ) : GUCEF_NULL;
                if ( GUCEF_NULL != rc )
                {
                    rc->meshAsset.assetId = meshId;
                    rc->meshAsset.revision = rev;
                    rc->renderingDistance = rdist;
                    rc->visible = vis;
                    rc->castShadows = cs;
                    rc->isSkinned = sk;
                    rc->isStatic = st;
                    rc->receivesDecals = rd;
                    rc->materialOverrides.clear();
                }
                for ( UInt32 mi = 0U; mi < matCount; ++mi )
                {
                    CORE::CString mat;
                    if ( !r.ReadString( mat ) )
                        return false;
                    if ( GUCEF_NULL != rc )
                        rc->materialOverrides.push_back( mat );
                }
            }
            else if ( 3U == encMode )
            {
                UInt32 lt = 1U;
                Float32 col[ 3 ] = { 1.0f, 1.0f, 1.0f }, inten = 1.0f, rng = 25.0f;
                Float32 ia = 30.0f, oa = 45.0f, ac = 0.0001f, al = 0.0f, aq = 1.0f, rw = 1.0f, rh = 1.0f;
                bool cs = true;
                CORE::CString prof;
                if ( !r.ReadVarUInt32( lt ) || !r.ReadFloat32( col[ 0 ] ) || !r.ReadFloat32( col[ 1 ] ) || !r.ReadFloat32( col[ 2 ] ) ||
                     !r.ReadFloat32( inten ) || !r.ReadFloat32( rng ) || !r.ReadFloat32( ia ) || !r.ReadFloat32( oa ) ||
                     !r.ReadFloat32( ac ) || !r.ReadFloat32( al ) || !r.ReadFloat32( aq ) ||
                     !r.ReadFloat32( rw ) || !r.ReadFloat32( rh ) || !r.ReadBool( cs ) || !r.ReadString( prof ) )
                    return false;
                if ( GUCEF_NULL != mem && GUCEF_NULL != desc && desc->name == "Light" )
                {
                    SLightComponent* lcComp = static_cast< SLightComponent* >( mem );
                    lcComp->lightType = lt;
                    lcComp->color[ 0 ] = col[ 0 ]; lcComp->color[ 1 ] = col[ 1 ]; lcComp->color[ 2 ] = col[ 2 ];
                    lcComp->intensity = inten; lcComp->range = rng;
                    lcComp->innerAngleDeg = ia; lcComp->outerAngleDeg = oa;
                    lcComp->attenuationConst = ac; lcComp->attenuationLinear = al; lcComp->attenuationQuad = aq;
                    lcComp->rectSize[ 0 ] = rw; lcComp->rectSize[ 1 ] = rh;
                    lcComp->castShadows = cs;
                    lcComp->lightProfile = prof;
                }
            }
            else if ( 4U == encMode )
            {
                UInt32 pCount = 0U;
                if ( !r.ReadVarUInt32( pCount ) )
                    return false;
                SPropertyBagComponent* bag = ( GUCEF_NULL != mem && GUCEF_NULL != desc && desc->name == "PropertyBag" )
                    ? static_cast< SPropertyBagComponent* >( mem ) : GUCEF_NULL;
                if ( GUCEF_NULL != bag )
                    bag->entries.clear();
                for ( UInt32 pi = 0U; pi < pCount; ++pi )
                {
                    SScenePropertyEntry entry;
                    if ( !r.ReadString( entry.name ) || !r.ReadString( entry.type ) || !r.ReadString( entry.value ) )
                        return false;
                    if ( GUCEF_NULL != bag )
                        bag->entries.push_back( entry );
                }
            }
            else
            {
                UInt32 fieldCount = 0U;
                if ( !r.ReadVarUInt32( fieldCount ) )
                    return false;
                for ( UInt32 fi = 0U; fi < fieldCount; ++fi )
                {
                    CORE::CString fname;
                    UInt8 ftype = 0U;
                    if ( !r.ReadString( fname ) || !r.ReadUInt8( ftype ) )
                        return false;

                    UInt8* dst = GUCEF_NULL;
                    if ( GUCEF_NULL != mem && GUCEF_NULL != desc )
                    {
                        for ( size_t dfi = 0U; dfi < desc->fields.size(); ++dfi )
                        {
                            if ( desc->fields[ dfi ].name == fname )
                            {
                                dst = static_cast< UInt8* >( mem ) + desc->fields[ dfi ].byteOffset;
                                break;
                            }
                        }
                    }

                    switch ( static_cast< TSceneFieldType >( ftype ) )
                    {
                        case SCENEFIELD_BOOL:    { bool v = false; if ( !r.ReadBool( v ) ) return false; if ( dst ) *reinterpret_cast< bool* >( dst ) = v; break; }
                        case SCENEFIELD_INT32:   { Int32 v = 0; if ( !r.ReadVarInt32( v ) ) return false; if ( dst ) *reinterpret_cast< Int32* >( dst ) = v; break; }
                        case SCENEFIELD_UINT32:  { UInt32 v = 0U; if ( !r.ReadVarUInt32( v ) ) return false; if ( dst ) *reinterpret_cast< UInt32* >( dst ) = v; break; }
                        case SCENEFIELD_INT64:   { Int64 v = 0; if ( !r.ReadVarInt64( v ) ) return false; if ( dst ) *reinterpret_cast< Int64* >( dst ) = v; break; }
                        case SCENEFIELD_UINT64:  { UInt64 v = 0ULL; if ( !r.ReadFixed64( v ) ) return false; if ( dst ) *reinterpret_cast< UInt64* >( dst ) = v; break; }
                        case SCENEFIELD_FLOAT32: { Float32 v = 0.0f; if ( !r.ReadFloat32( v ) ) return false; if ( dst ) *reinterpret_cast< Float32* >( dst ) = v; break; }
                        case SCENEFIELD_FLOAT64: { Float64 v = 0.0; if ( !r.ReadFloat64( v ) ) return false; if ( dst ) *reinterpret_cast< Float64* >( dst ) = v; break; }
                        case SCENEFIELD_STRING:  { CORE::CString v; if ( !r.ReadString( v ) ) return false; if ( dst ) *reinterpret_cast< CORE::CString* >( dst ) = v; break; }
                        case SCENEFIELD_ENTITY_REF: { UInt64 v = 0ULL; if ( !r.ReadFixed64( v ) ) return false; if ( dst ) *reinterpret_cast< SEntityId* >( dst ) = SEntityId::FromPackedUInt64( v ); break; }
                        default: break;
                    }
                }
            }
        }
    }

    for ( size_t i = 0U; i < createdIds.size(); ++i )
    {
        if ( parentGuids[ i ].IsValid() )
        {
            const SEntityId pId = world.FindEntityByGuid( parentGuids[ i ] );
            if ( pId.IsValid() )
                world.SetParent( createdIds[ i ], pId, socketNames[ i ] );
        }
    }

    world.SetNextSpawnSeq( nextSpawnSeq );
    world.SetNextGuidSeed( nextGuidSeed );
    world.PropagateTransforms();
    return !r.HasFailed();
}

bool
CSceneSerializer::SaveFixedWorldToBinary( const CSceneWorldFixed& world, CORE::CDynamicBuffer& outBuffer )
{
    outBuffer.Clear();
    CORE::CBinaryWireWriter w( outBuffer );
    w.WriteFixed32( BinarySnapshotMagic );
    w.WriteFixed32( BinarySnapshotVersion );
    w.WriteUInt8( 1U ); /* kind 1 = CSceneWorldFixed */
    w.WriteFixed64( world.GetTickCount() );
    w.WriteFixed64( world.GetRngState() );
    w.WriteFixed64( world.GetNextSpawnSeq() );
    w.WriteFixed64( world.GetNextGuidSeed() );

    GUCEF::vector< SEntityId > alive;
    world.GetAliveEntities( alive );
    w.WriteVarUInt32( static_cast< UInt32 >( alive.size() ) );
    for ( size_t i = 0U; i < alive.size(); ++i )
    {
        const SEntityId id = alive[ i ];
        const SEntityGuid guid = world.GetEntityGuid( id );
        w.WriteFixed64( guid.high );
        w.WriteFixed64( guid.low );
        w.WriteUInt8( static_cast< UInt8 >( world.GetLifecycle( id ) ) );

        const CSceneWorldFixed::TTransformData& td = world.GetTransforms().GetTransform( id.index );
        w.WriteFixed64( static_cast< UInt64 >( td.localPos.x.GetRaw() ) );
        w.WriteFixed64( static_cast< UInt64 >( td.localPos.y.GetRaw() ) );
        w.WriteFixed64( static_cast< UInt64 >( td.localPos.z.GetRaw() ) );
        w.WriteFixed64( static_cast< UInt64 >( td.localRot.x.GetRaw() ) );
        w.WriteFixed64( static_cast< UInt64 >( td.localRot.y.GetRaw() ) );
        w.WriteFixed64( static_cast< UInt64 >( td.localRot.z.GetRaw() ) );
        w.WriteFixed64( static_cast< UInt64 >( td.localRot.w.GetRaw() ) );
    }
    return !w.HasFailed();
}

bool
CSceneSerializer::LoadFixedWorldFromBinary( CSceneWorldFixed& world, const CORE::CDynamicBuffer& inBuffer )
{
    CORE::CBinaryWireReader r( inBuffer );
    UInt32 magic = 0U, version = 0U;
    UInt8 kind = 0U;
    if ( !r.ReadFixed32( magic ) || magic != BinarySnapshotMagic )
        return false;
    if ( !r.ReadFixed32( version ) || ( version != BinarySnapshotVersion && version != BinarySnapshotVersionV1 ) )
        return false;
    if ( !r.ReadUInt8( kind ) || kind != 1U )
        return false;

    UInt64 tickCount = 0ULL, rngState = 0ULL, nextSpawnSeq = 0ULL, nextGuidSeed = 0ULL;
    if ( !r.ReadFixed64( tickCount ) || !r.ReadFixed64( rngState ) ||
         !r.ReadFixed64( nextSpawnSeq ) || !r.ReadFixed64( nextGuidSeed ) )
        return false;

    UInt32 count = 0U;
    if ( !r.ReadVarUInt32( count ) )
        return false;

    world.ClearAllEntities();
    world.SetTickCount( tickCount );
    world.SetRngState( rngState );
    world.SetNextSpawnSeq( 1ULL );
    world.SetNextGuidSeed( nextGuidSeed );

    for ( UInt32 i = 0U; i < count; ++i )
    {
        SEntityGuid guid;
        UInt8 lc = 0U;
        UInt64 raw[ 7 ];
        if ( !r.ReadFixed64( guid.high ) || !r.ReadFixed64( guid.low ) || !r.ReadUInt8( lc ) )
            return false;
        for ( int k = 0; k < 7; ++k )
        {
            if ( !r.ReadFixed64( raw[ k ] ) )
                return false;
        }
        const SEntityId id = world.CreateEntity( guid );
        if ( static_cast< UInt8 >( ENTITYLIFECYCLE_ACTIVE ) == lc )
            world.ActivateEntity( id );
        CSceneWorldFixed::TPos3 p( MATH::TFixed32_32::FromRaw( static_cast< Int64 >( raw[ 0 ] ) ),
                                   MATH::TFixed32_32::FromRaw( static_cast< Int64 >( raw[ 1 ] ) ),
                                   MATH::TFixed32_32::FromRaw( static_cast< Int64 >( raw[ 2 ] ) ) );
        CSceneWorldFixed::TQuat q = CSceneWorldFixed::TQuat::FromXYZW(
                                   MATH::TFixed32_32::FromRaw( static_cast< Int64 >( raw[ 3 ] ) ),
                                   MATH::TFixed32_32::FromRaw( static_cast< Int64 >( raw[ 4 ] ) ),
                                   MATH::TFixed32_32::FromRaw( static_cast< Int64 >( raw[ 5 ] ) ),
                                   MATH::TFixed32_32::FromRaw( static_cast< Int64 >( raw[ 6 ] ) ) );
        CSceneWorldFixed::TVec3 s( MATH::CTNumericTraits< MATH::TFixed32_32 >::One(),
                                   MATH::CTNumericTraits< MATH::TFixed32_32 >::One(),
                                   MATH::CTNumericTraits< MATH::TFixed32_32 >::One() );
        world.SetLocalTransform( id, p, q, s );
    }
    world.SetNextSpawnSeq( nextSpawnSeq );
    world.SetNextGuidSeed( nextGuidSeed );
    world.PropagateTransforms();
    return !r.HasFailed();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */
