/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CGLOBPATTERN_H
#include "gucefCORE_CGlobPattern.h"
#define GUCEF_CORE_CGLOBPATTERN_H
#endif /* GUCEF_CORE_CGLOBPATTERN_H ? */

#include "gucefPRODMAN_CFleetTargetSelector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Whether the text is one of the list, ignoring case */
static bool
IsInList( const CORE::CString& text, const CORE::CString::StringVector& list )
{GUCEF_TRACE;

    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ].Equals( text, false ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetTargetSelector::CFleetTargetSelector( void )
    : CORE::CIDataNodeSerializable()
    , machineIds()
    , namePatterns()
    , osList()
    , archList()
    , requiredCapabilities()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetTargetSelector::CFleetTargetSelector( const CFleetTargetSelector& src )
    : CORE::CIDataNodeSerializable( src )
    , machineIds( src.machineIds )
    , namePatterns( src.namePatterns )
    , osList( src.osList )
    , archList( src.archList )
    , requiredCapabilities( src.requiredCapabilities )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetTargetSelector::~CFleetTargetSelector()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetTargetSelector&
CFleetTargetSelector::operator=( const CFleetTargetSelector& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        machineIds = src.machineIds;
        namePatterns = src.namePatterns;
        osList = src.osList;
        archList = src.archList;
        requiredCapabilities = src.requiredCapabilities;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CFleetTargetSelector::operator==( const CFleetTargetSelector& other ) const
{GUCEF_TRACE;

    return machineIds == other.machineIds                   &&
           namePatterns == other.namePatterns               &&
           osList == other.osList                           &&
           archList == other.archList                       &&
           requiredCapabilities == other.requiredCapabilities;
}

/*-------------------------------------------------------------------------*/

bool
CFleetTargetSelector::operator!=( const CFleetTargetSelector& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CFleetTargetSelector::IsEmpty( void ) const
{GUCEF_TRACE;

    return machineIds.empty() && namePatterns.empty() && osList.empty() && archList.empty() && requiredCapabilities.empty();
}

/*-------------------------------------------------------------------------*/

bool
CFleetTargetSelector::MatchesAnyPattern( const CORE::CString& name, const CORE::CString::StringVector& patterns )
{GUCEF_TRACE;

    for ( size_t i=0; i<patterns.size(); ++i )
        if ( CORE::CGlobPattern::IsMatch( patterns[ i ], name, false ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFleetTargetSelector::Matches( const CFleetNodeInfo& node ) const
{GUCEF_TRACE;

    if ( IsEmpty() )
        return false;
    if ( !machineIds.empty() && !IsInList( node.machineId, machineIds ) )
        return false;
    if ( !namePatterns.empty() && !MatchesAnyPattern( node.name, namePatterns ) )
        return false;
    if ( !osList.empty() && !IsInList( node.os, osList ) )
        return false;
    if ( !archList.empty() && !IsInList( node.arch, archList ) )
        return false;
    for ( size_t i=0; i<requiredCapabilities.size(); ++i )
        if ( !node.HasCapability( requiredCapabilities[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetTargetSelector::Serialize( CORE::CDataNode& domRootNode                        ,
                                 const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    return domRootNode.SetValuesOfChildByName( "machineIds", machineIds )                    &&
           domRootNode.SetValuesOfChildByName( "namePatterns", namePatterns )                &&
           domRootNode.SetValuesOfChildByName( "os", osList )                                &&
           domRootNode.SetValuesOfChildByName( "arch", archList )                            &&
           domRootNode.SetValuesOfChildByName( "requiredCapabilities", requiredCapabilities );
}

/*-------------------------------------------------------------------------*/

bool
CFleetTargetSelector::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                   const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    domRootNode.GetStringListByName( "machineIds", machineIds );
    domRootNode.GetStringListByName( "namePatterns", namePatterns );
    domRootNode.GetStringListByName( "os", osList );
    domRootNode.GetStringListByName( "arch", archList );
    domRootNode.GetStringListByName( "requiredCapabilities", requiredCapabilities );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CFleetTargetSelector::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CFleetTargetSelector( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFleetTargetSelector::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CFleetTargetSelector";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
