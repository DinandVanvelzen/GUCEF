/*
 *  assetpluginUNITY: reads the binary form of Behavior Designer trees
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

#ifndef GUCEF_CORE_CSHA1_H
#include "gucefCORE_CSha1.h"
#define GUCEF_CORE_CSHA1_H
#endif /* GUCEF_CORE_CSHA1_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#include "assetpluginUNITY_CUnityBehaviorDesignerBinary.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/*-------------------------------------------------------------------------*/

const char* const FieldPrefix = "field_";

/** The properties of the tasks of the package, by type */
const char* const KnownTypes[] =
{
    "SharedBool", "SharedFloat", "SharedInt", "SharedString", "SharedVector2", "SharedVector3", "SharedGameObject", "SharedTransform", "SharedGenericVariable", "SharedObject", "SharedColor",
    "SharedVariable", "SharedGameObjectList", "SharedTransformList", "SharedObjectList", "SharedRect", "SharedVector4", "SharedQuaternion", "SharedLayerMask", "SharedNamedVariable",
    "Boolean", "Int32", "Single", "String", "Vector2", "Vector3", "AbortType", "Operation", "LayerMask", "ExternalBehavior[]", "Conditional", "Task", "Behavior", GUCEF_NULL
};
const char* const KnownNames[] =
{
    "abortType", "count", "repeatForever", "endOnFailure", "waitTime", "randomWait", "randomWaitMin", "randomWaitMax", "text", "logError", "logTime", "eventName", "storedValue1", "storedValue2",
    "storedValue3", "reevaluate", "conditionalTask", "graphLabel", "successProbability", "seed", "useSeed", "externalBehaviors", "variables", "collapsed", "variable", "compareTo", "targetVariable",
    "targetValue", "operation", "float1", "float2", "integer1", "integer2", "bool1", "bool2", "string1", "string2", "storeResult", "behaviorGameObject", "group", "waitForCompletion", "synchronizeVariables",
    "pauseBehavior", "restartBehavior", "maxTaskAccessCount", "waitUntilTaskIsAvailable", "speed", "angularSpeed", "arriveDistance", "stopOnTaskEnd", "updateRotation", "target", "targetPosition",
    "targetGameObject", "targetObject", "targetObjects", "targetTag", "objectLayerMask", "ignoreLayerMask", "fieldOfViewAngle", "viewDistance", "offset", "targetOffset", "returnedObject", "waypoints",
    "randomPatrol", "waypointPauseDuration", "magnitude", "lineOfSight", "fleedDistance", "lookAheadDistance", "minWanderDistance", "maxWanderDistance", "wanderRate", "minPauseDuration",
    "maxPauseDuration", "targetRetries", "usePhysics2D", "tag", "fieldName", "componentName", "propertyName", "methodName", "message", "value", "name", GUCEF_NULL
};

/*-------------------------------------------------------------------------*/

Int32
ReadInt32( const UInt8* bytes )
{
    return (Int32) ( (UInt32) bytes[ 0 ] | ( (UInt32) bytes[ 1 ] << 8 ) | ( (UInt32) bytes[ 2 ] << 16 ) | ( (UInt32) bytes[ 3 ] << 24 ) );
}

/*-------------------------------------------------------------------------*/

Float32
ReadFloat32( const UInt8* bytes )
{
    const Int32 bits = ReadInt32( bytes );
    Float32 value = 0.0f;
    memcpy( &value, &bits, 4 );
    return value;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CUnityBehaviorDesignerBinary::CUnityBehaviorDesignerBinary( void )
    : m_hashes()
    , m_entryPositions()
    , m_dataPositions()
    , m_bytes()
    , m_names()
    , m_isDigest( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CUnityBehaviorDesignerBinary::HashOfName( const CORE::CString& name, const bool isDigest )
{GUCEF_TRACE;

    if ( isDigest )
    {
        UInt8 digest[ CORE::CSha1::DigestSize ];
        CORE::CSha1::Hash( name.C_String(), name.IsNULLOrEmpty() ? 0 : name.ByteSize() - 1, digest );
        return (UInt32) ReadInt32( digest );
    }
    UInt32 hash = 0;
    for ( const char* c = name.C_String(); 0 != *c; ++c )
        hash = hash * 31 + (UInt8) *c;
    return hash;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityBehaviorDesignerBinary::HashOf( const CORE::CString& typeName, const CORE::CString& name, const bool isDigest )
{GUCEF_TRACE;

    return HashOfName( typeName, isDigest ) + HashOfName( name, isDigest );
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerBinary::NameField( BEHAVETREE::CBehaveSourceField& field, const CORE::CString& typeName, const CORE::CString& name )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<2; ++i )
        if ( field.GetName() == CORE::CString( FieldPrefix ) + CORE::UInt32ToString( HashOf( typeName, name, 0 == i ) ) )
        {
            field.SetName( name );
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerBinary::ReadBytes( const CORE::CDataNode& mapping, const CORE::CString& member, TByteVector& bytes )
{GUCEF_TRACE;

    // written as a hexadecimal text; the older name of the member of the values and the newer one differ
    return CUnityYamlReader::GetByteArray( mapping, member, bytes );
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerBinary::ReadNumbers( const CORE::CDataNode& mapping, const CORE::CString& member, TInt32Vector& numbers )
{GUCEF_TRACE;

    numbers.clear();
    // a sequence of numbers, or a hexadecimal text of them
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( mapping.FindChild( member ), items );
    if ( !items.empty() )
    {
        for ( size_t i=0; i<items.size(); ++i )
        {
            Int64 number = 0;
            if ( !CUnityYamlReader::ParseInt64( CUnityYamlReader::GetItemText( *items[ i ] ), number ) )
                return false;
            numbers.push_back( (Int32) number );
        }
        return true;
    }
    TByteVector bytes;
    if ( !ReadBytes( mapping, member, bytes ) || 0 != bytes.size() % 4 )
        return false;
    for ( size_t i=0; i<bytes.size(); i+=4 )
        numbers.push_back( ReadInt32( &bytes[ i ] ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityBehaviorDesignerBinary::MakeNames( void )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > nameHashes;
    for ( const char* const* name = KnownNames; GUCEF_NULL != *name; ++name )
        nameHashes.push_back( HashOfName( *name, m_isDigest ) );
    for ( const char* const* type = KnownTypes; GUCEF_NULL != *type; ++type )
    {
        const UInt32 typeHash = HashOfName( *type, m_isDigest );
        for ( size_t n=0; n<nameHashes.size(); ++n )
            m_names.insert( std::make_pair( typeHash + nameHashes[ n ], std::make_pair( CORE::CString( *type ), CORE::CString( KnownNames[ n ] ) ) ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerBinary::GetBytes( const size_t entry, const UInt8*& bytes, UInt32& size ) const
{GUCEF_TRACE;

    if ( entry >= m_entryPositions.size() )
        return false;
    const size_t position = (size_t) m_entryPositions[ entry ];
    if ( m_entryPositions[ entry ] < 0 || position >= m_dataPositions.size() )
        return false;
    const Int32 begin = m_dataPositions[ position ];
    const Int32 end = position + 1 < m_dataPositions.size() ? m_dataPositions[ position + 1 ] : (Int32) m_bytes.size();
    if ( begin < 0 || end < begin || (size_t) end > m_bytes.size() )
        return false;
    size = (UInt32) ( end - begin );
    bytes = 0 == size ? GUCEF_NULL : &m_bytes[ (size_t) begin ];
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityBehaviorDesignerBinary::GetText( const size_t entry ) const
{GUCEF_TRACE;

    const UInt8* bytes = GUCEF_NULL;
    UInt32 size = 0;
    if ( !GetBytes( entry, bytes, size ) || 0 == size || !CORE::CString::IsValidUtf8( reinterpret_cast< const char* >( bytes ), size ) )
        return CORE::CString::Empty;
    return CORE::CString( reinterpret_cast< const char* >( bytes ), size );
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerBinary::Find( const size_t begin, const size_t end, const UInt32 hash, size_t& entry ) const
{GUCEF_TRACE;

    for ( size_t i=begin; i<end; ++i )
        if ( (UInt32) m_hashes[ i ] == hash )
        {
            entry = i;
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CVariant
CUnityBehaviorDesignerBinary::GetValue( const size_t entry, const CORE::CString& typeName ) const
{GUCEF_TRACE;

    const UInt8* bytes = GUCEF_NULL;
    UInt32 size = 0;
    return GetBytes( entry, bytes, size ) ? MakeValue( bytes, size, typeName ) : CORE::CVariant();
}

/*-------------------------------------------------------------------------*/

CORE::CVariant
CUnityBehaviorDesignerBinary::DecodeValue( const CORE::CString& hexText, const CORE::CString& typeName )
{GUCEF_TRACE;

    CORE::CDataNode mapping;
    mapping.SetAttribute( "bytes", hexText );
    TByteVector bytes;
    if ( !ReadBytes( mapping, "bytes", bytes ) || bytes.empty() )
        return CORE::CVariant( hexText );
    return MakeValue( &bytes[ 0 ], (UInt32) bytes.size(), typeName );
}

/*-------------------------------------------------------------------------*/

CORE::CVariant
CUnityBehaviorDesignerBinary::MakeValue( const UInt8* bytes, const UInt32 size, const CORE::CString& typeName )
{GUCEF_TRACE;

    if ( "String" == typeName && ( 0 == size || CORE::CString::IsValidUtf8( reinterpret_cast< const char* >( bytes ), size ) ) )
        return CORE::CVariant( 0 == size ? CORE::CString::Empty : CORE::CString( reinterpret_cast< const char* >( bytes ), size ) );
    if ( "Boolean" == typeName && 1 == size )
        return CORE::CVariant( 0 != bytes[ 0 ] );
    if ( "Single" == typeName && 4 == size )
        return CORE::CVariant( ReadFloat32( bytes ) );
    if ( typeName.StartsWith( "Vector" ) && typeName.HasSubstr( "Int" ) < 0 && size >= 8 && 0 == size % 4 )
    {
        CORE::CString text;
        for ( UInt32 i=0; i<size; i+=4 )
            text += ( 0 == i ? "" : "," ) + CORE::FloatToString( ReadFloat32( bytes + i ) );
        return CORE::CVariant( text );
    }
    // a value of an enumeration, the number of an object or a plain number
    if ( 4 == size && !typeName.IsNULLOrEmpty() )
        return CORE::CVariant( ReadInt32( bytes ) );
    if ( 0 == size )
        return CORE::CVariant();
    return CORE::CVariant( CORE::ConvertBytesToLowerHexString( bytes, size ) );
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerBinary::ReadVariable( const size_t entry, const size_t end, const UInt32 parentHash, BEHAVETREE::CBehaveSourceField& field, size_t& last ) const
{GUCEF_TRACE;

    // the members follow the entry of the variable, their numbers are added to the number of the variable
    size_t member = 0;
    last = entry;
    if ( !Find( entry, end, parentHash + HashOf( "String", "Type", m_isDigest ), member ) || member > entry + 1 )
        return false;
    const CORE::CString typeName = CUnityBehaviorReader::GetShortTypeName( GetText( member ) );
    if ( !typeName.StartsWith( "Shared" ) )
        return false;
    field.SetSourceType( typeName );
    last = member;

    const CORE::CString valueType = typeName.SubstrFromRange( 6, typeName.Length() );
    static const char* const plainNames[][ 2 ] = { { "Float", "Single" }, { "Bool", "Boolean" }, { "Int", "Int32" } };
    CORE::CString storedType = valueType;
    for ( UInt32 i=0; i<3; ++i )
        if ( valueType == plainNames[ i ][ 0 ] )
            storedType = plainNames[ i ][ 1 ];

    CORE::CString name;
    bool isShared = false;
    if ( Find( last, end, parentHash + HashOf( "String", "Name", m_isDigest ), member ) )
    {
        name = GetText( member );
        last = member > last ? member : last;
    }
    const char* const flags[] = { "IsShared", "IsGlobal", "IsDynamic" };
    for ( UInt32 i=0; i<3; ++i )
        if ( Find( entry, end, parentHash + HashOf( "Boolean", flags[ i ], m_isDigest ), member ) )
        {
            isShared = isShared || GetValue( member, "Boolean" ).AsBool( false );
            last = member > last ? member : last;
        }
    if ( Find( entry, end, parentHash + HashOf( storedType, "mValue", m_isDigest ), member ) )
    {
        field.SetValue( GetValue( member, storedType ) );
        last = member > last ? member : last;
    }
    field.SetKeyName( isShared ? name : CORE::CString::Empty );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityBehaviorDesignerBinary::ReadTask( BEHAVETREE::CBehaveSourceNode& task, const size_t begin, const size_t end, const UInt32 parentHash, const BEHAVETREE::CBehaveSourceNode* parent ) const
{GUCEF_TRACE;

    size_t i = begin;
    for ( ; i<end; ++i )
    {
        const UInt32 hash = (UInt32) m_hashes[ i ] - parentHash;
        if ( hash == HashOf( "String", "FriendlyName", m_isDigest ) )
            task.SetName( GetText( i ) );
        else if ( hash == HashOf( "String", "NodeDataComment", m_isDigest ) )
            task.SetComment( GetText( i ) );
        else if ( hash == HashOf( "Vector2", "NodeDataOffset", m_isDigest ) )
        {
            const UInt8* bytes = GUCEF_NULL;
            UInt32 size = 0;
            if ( GetBytes( i, bytes, size ) && 8 == size )
                CUnityBehaviorDesignerData::Place( task, ReadFloat32( bytes ), ReadFloat32( bytes + 4 ), parent );
        }
        else if ( hash == HashOf( "Boolean", "Disabled", m_isDigest ) || hash == HashOf( "Boolean", "NodeDataDisabled", m_isDigest ) )
        {
            if ( GetValue( i, "Boolean" ).AsBool( false ) )
                task.SetField( BEHAVETREE::CBehaveSourceField( CUnityBehaviorDesignerData::DisabledField, "Boolean", CORE::CVariant( true ) ) );
        }
        else if ( hash == HashOf( "Int32", "ID", m_isDigest ) || hash == HashOf( "Boolean", "IsInstant", m_isDigest ) || hash == HashOf( "Boolean", "Instant", m_isDigest ) ||
                  hash == HashOf( "Boolean", "NodeDataIsBreakpoint", m_isDigest ) || hash == HashOf( "Boolean", "NodeDataCollapsed", m_isDigest ) ||
                  hash == HashOf( "Int32", "NodeDataColorIndex", m_isDigest ) || hash == HashOf( "List`1", "NodeDataWatchedFields", m_isDigest ) || hash == HashOf( "List", "NodeDataWatchedFields", m_isDigest ) )
            continue;
        else
        {
            const TNameMap::const_iterator known = m_names.find( hash );
            const bool isKnown = known != m_names.end();
            BEHAVETREE::CBehaveSourceField field( isKnown ? (*known).second.second : CORE::CString( FieldPrefix ) + CORE::UInt32ToString( hash ), isKnown ? (*known).second.first : CORE::CString::Empty, CORE::CVariant() );
            size_t last = i;
            if ( ReadVariable( i, end, (UInt32) m_hashes[ i ], field, last ) )
            {
                task.SetField( field );
                i = last;
                continue;
            }
            if ( isKnown && "conditionalTask" == field.GetName() )
            {
                // the entry holds the class of the task, its properties follow
                BEHAVETREE::TBehaveSourceNodeNoLockPtr condition = BEHAVETREE::CBehaveSourceNode::Make( GetText( i ), CUnityBehaviorReader::GetShortTypeName( GetText( i ) ) );
                if ( !condition->GetClassName().IsNULLOrEmpty() )
                {
                    ReadTask( *condition, i + 1, end, (UInt32) m_hashes[ i ], &task );
                    task.AddCondition( condition );
                    return;
                }
                continue;
            }
            field.SetValue( GetValue( i, field.GetSourceType() ) );
            if ( field.HasValue() )
                task.SetField( field );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerBinary::Read( const CORE::CDataNode& taskData, CUnityBehaviorDesignerData& data, CORE::CString& problem )
{GUCEF_TRACE;

    CUnityYamlReader::TNodeList types;
    CUnityYamlReader::GetItems( taskData.FindChild( "types" ), types );
    if ( types.empty() )
        return true;
    const CORE::CDataNode* fields = taskData.FindChild( "fieldSerializationData" );
    CUnityBehaviorDesignerBinary reader;
    TInt32Vector parents, starts, variableStarts;
    if ( GUCEF_NULL == fields || !ReadNumbers( taskData, "parentIndex", parents ) || !ReadNumbers( taskData, "startIndex", starts ) ||
         !ReadNumbers( *fields, "fieldNameHash", reader.m_hashes ) || !ReadNumbers( *fields, "startIndex", reader.m_entryPositions ) || !ReadNumbers( *fields, "dataPosition", reader.m_dataPositions ) ||
         ( !ReadBytes( *fields, "byteDataArray", reader.m_bytes ) && !ReadBytes( *fields, "byteData", reader.m_bytes ) ) || ( reader.m_bytes.empty() && !ReadBytes( *fields, "byteData", reader.m_bytes ) ) )
    {
        problem = "the lists of the binary form cannot be read";
        return false;
    }
    const size_t entryCount = reader.m_hashes.size();
    if ( parents.size() != types.size() || starts.size() != types.size() || reader.m_entryPositions.size() != entryCount )
    {
        problem = "the lists of the binary form do not belong together";
        return false;
    }
    for ( size_t t=0; t<starts.size(); ++t )
        if ( starts[ t ] < 0 || (size_t) starts[ t ] >= entryCount || ( t > 0 && starts[ t ] < starts[ t-1 ] ) )
        {
            problem = "the binary form names properties that it does not have";
            return false;
        }

    // the first property of a task is its number: it tells which way the numbers of the names were made
    const UInt32 first = (UInt32) reader.m_hashes[ (size_t) starts[ 0 ] ];
    reader.m_isDigest = first == HashOf( "Int32", "ID", true );
    if ( !reader.m_isDigest && first != HashOf( "Int32", "ID", false ) )
    {
        problem = "the binary form is of a version whose names of properties are not known";
        return false;
    }
    reader.MakeNames();

    ReadNumbers( taskData, "variableStartIndex", variableStarts );
    for ( size_t v=0; v<variableStarts.size(); ++v )
    {
        const size_t begin = (size_t) variableStarts[ v ];
        const size_t end = v+1 < variableStarts.size() ? (size_t) variableStarts[ v+1 ] : (size_t) starts[ 0 ];
        BEHAVETREE::CBehaveSourceField variable;
        size_t last = 0;
        if ( variableStarts[ v ] < 0 || begin >= entryCount || end > entryCount || !reader.ReadVariable( begin, end, 0, variable, last ) )
        {
            data.notes.push_back( "A variable of the tree cannot be read" );
            continue;
        }
        size_t nameEntry = 0;
        if ( reader.Find( begin, end, HashOf( "String", "Name", reader.m_isDigest ), nameEntry ) )
            variable.SetName( reader.GetText( nameEntry ) );
        data.variables.push_back( variable );
    }

    // a task stands behind its parent in the lists, the children of a task are in their order
    BEHAVETREE::CBehaveSourceNode::TNodeVector tasks;
    for ( size_t t=0; t<types.size(); ++t )
    {
        BEHAVETREE::TBehaveSourceNodeNoLockPtr task = BEHAVETREE::CBehaveSourceNode::Make( CUnityYamlReader::GetItemText( *types[ t ] ), CORE::CString::Empty );
        const Int32 parent = parents[ t ];
        if ( parent >= (Int32) t )
        {
            problem = "the binary form has a task before its parent";
            return false;
        }
        const BEHAVETREE::CBehaveSourceNode* place = parent >= 0 ? &*tasks[ (size_t) parent ] : ( 1 == t && !tasks.empty() ? &*tasks[ 0 ] : GUCEF_NULL );
        reader.ReadTask( *task, (size_t) starts[ t ], t+1 < starts.size() ? (size_t) starts[ t+1 ] : entryCount, 0, place );
        if ( task->GetName().IsNULLOrEmpty() )
            task->SetName( CUnityBehaviorReader::GetShortTypeName( task->GetClassName() ) );
        tasks.push_back( task );
        // the entry task is no task of the tree: what it leads to is the root
        if ( parent >= 0 && !tasks[ (size_t) parent ]->GetClassName().EndsWith( ".EntryTask" ) )
            tasks[ (size_t) parent ]->AddChild( task );
        else if ( task->GetClassName().EndsWith( ".EntryTask" ) )
            continue;
        else if ( data.root.IsNULL() )
            data.root = task;
        else
            data.detachedTasks.push_back( task );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
