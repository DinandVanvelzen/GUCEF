/*
 *  assetpluginUNREAL: reader of the BlackboardData assets of Unreal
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#include "assetpluginUNREAL_CUnrealBlackboardReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealBlackboardReader::CUnrealBlackboardReader( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver )
    : CUnrealAiAssetReader( package, resolver )
    , m_keyTypeCounts()
    , m_unsupportedKeyTypes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealBlackboardReader::~CUnrealBlackboardReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CUnrealBlackboardReader::TClassCountMap&
CUnrealBlackboardReader::GetKeyTypeCounts( void ) const
{GUCEF_TRACE;

    return m_keyTypeCounts;
}

/*-------------------------------------------------------------------------*/

const CUnrealBlackboardReader::TClassCountMap&
CUnrealBlackboardReader::GetUnsupportedKeyTypes( void ) const
{GUCEF_TRACE;

    return m_unsupportedKeyTypes;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBlackboardReader::GetKeyTypeOfClass( const CORE::CString& className, BEHAVETREE::TBlackboardKeyType& keyType )
{GUCEF_TRACE;

    if ( "BlackboardKeyType_Object" == className )
        keyType = BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT;
    else
    if ( "BlackboardKeyType_Class" == className )
        keyType = BEHAVETREE::BLACKBOARDKEYTYPE_CLASS;
    else
    if ( "BlackboardKeyType_Enum" == className || "BlackboardKeyType_NativeEnum" == className )
        keyType = BEHAVETREE::BLACKBOARDKEYTYPE_ENUM;
    else
    if ( "BlackboardKeyType_Int" == className )
        keyType = BEHAVETREE::BLACKBOARDKEYTYPE_INT;
    else
    if ( "BlackboardKeyType_Float" == className )
        keyType = BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT;
    else
    if ( "BlackboardKeyType_Bool" == className )
        keyType = BEHAVETREE::BLACKBOARDKEYTYPE_BOOL;
    else
    if ( "BlackboardKeyType_String" == className )
        keyType = BEHAVETREE::BLACKBOARDKEYTYPE_STRING;
    else
    if ( "BlackboardKeyType_Name" == className )
        keyType = BEHAVETREE::BLACKBOARDKEYTYPE_NAME;
    else
    if ( "BlackboardKeyType_Vector" == className )
        keyType = BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR;
    else
    if ( "BlackboardKeyType_Rotator" == className )
        keyType = BEHAVETREE::BLACKBOARDKEYTYPE_ROTATOR;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBlackboardReader::Read( UInt32 exportIndex, BEHAVETREE::CBlackboardDefinition& definition )
{GUCEF_TRACE;

    SetError( CORE::CString::Empty );
    CORE::CDataNode root( "root" );
    if ( !ReadProperties( exportIndex, "BlackboardData", root ) )
        return false;

    definition.Clear();
    definition.SetName( GetPackage().GetExports()[ exportIndex ].objectName );

    const CORE::CDataNode* parent = root.FindChild( "Parent" );
    if ( GUCEF_NULL != parent && 0 != parent->GetValue().AsInt32( 0 ) )
    {
        definition.SetParentName( GetNameOfReference( parent ) );
        CORE::CString vfsPath;
        if ( !ResolvePackageOfReference( parent, vfsPath ) )
            AddNote( "The parent blackboard " + definition.GetParentName() + " is not in the pack: the keys of the parent are not part of the definition" );
    }

    const CORE::CDataNode* keys = root.FindChild( "Keys" );
    if ( GUCEF_NULL == keys )
        return true;
    for ( const CORE::CDataNode* entry = keys->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        const CUnrealObjectProperties entryProps( *entry );
        const CORE::CString name = entryProps.GetString( "EntryName" );
        if ( name.IsNULLOrEmpty() || "None" == name )
        {
            AddNote( "A key without a name is left out" );
            continue;
        }

        UInt32 typeExport = 0;
        CORE::CString typeClass;
        CORE::CDataNode typeRoot( "root" );
        if ( !ReadReferencedExport( entry->FindChild( "KeyType" ), typeExport, typeClass, typeRoot ) )
        {
            AddNote( "The key " + name + " has no key type that can be read: it is left out" );
            continue;
        }
        BEHAVETREE::TBlackboardKeyType keyType = BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT;
        if ( !GetKeyTypeOfClass( typeClass, keyType ) )
        {
            ++m_unsupportedKeyTypes[ typeClass ];
            AddNote( "The key " + name + " has the key type class " + typeClass + ", which has no counterpart: the key is kept as an object of that class" );
            BEHAVETREE::CBlackboardKeyDefinition kept( name, BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT );
            kept.SetInstanceSynced( entryProps.GetBool( "bInstanceSynced", false ) );
            kept.SetBaseClass( typeClass );
            definition.AddKey( kept );
            continue;
        }
        ++m_keyTypeCounts[ typeClass ];

        BEHAVETREE::CBlackboardKeyDefinition key( name, keyType );
        key.SetInstanceSynced( entryProps.GetBool( "bInstanceSynced", false ) );
        if ( BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT == keyType || BEHAVETREE::BLACKBOARDKEYTYPE_CLASS == keyType )
            key.SetBaseClass( GetNameOfReference( typeRoot.FindChild( "BaseClass" ) ) );
        if ( BEHAVETREE::BLACKBOARDKEYTYPE_ENUM == keyType )
        {
            CORE::CString enumName = GetNameOfReference( typeRoot.FindChild( "EnumType" ) );
            if ( enumName.IsNULLOrEmpty() )
                enumName = CUnrealObjectProperties( typeRoot ).GetString( "EnumName" );
            if ( "None" == enumName )
                enumName = CORE::CString::Empty;
            key.SetEnumName( enumName );
        }
        definition.AddKey( key );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
