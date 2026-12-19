/*
 *  AssetWorkbenchLib: what a scene file attaches to a node of its tree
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

#include "AssetWorkbenchLib_CStageSceneObjectInfo.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageSceneObjectInfo::CStageSceneObjectInfo( void )
    : m_kind( KIND_OTHER )
    , m_name()
    , m_meshName()
    , m_materialNames()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStageSceneObjectInfo::EKind
CStageSceneObjectInfo::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CStageSceneObjectInfo::SetKind( EKind kind )
{GUCEF_TRACE;

    m_kind = kind;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStageSceneObjectInfo::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CStageSceneObjectInfo::SetName( const CORE::CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStageSceneObjectInfo::GetMeshName( void ) const
{GUCEF_TRACE;

    return m_meshName;
}

/*-------------------------------------------------------------------------*/

void
CStageSceneObjectInfo::SetMeshName( const CORE::CString& value )
{GUCEF_TRACE;

    m_meshName = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CStageSceneObjectInfo::GetMaterialNames( void ) const
{GUCEF_TRACE;

    return m_materialNames;
}

/*-------------------------------------------------------------------------*/

void
CStageSceneObjectInfo::SetMaterialNames( const CORE::CString::StringVector& value )
{GUCEF_TRACE;

    m_materialNames = value;
}

/*-------------------------------------------------------------------------*/

bool
CStageSceneObjectInfo::operator==( const CStageSceneObjectInfo& other ) const
{GUCEF_TRACE;

    return m_kind == other.m_kind && m_name == other.m_name && m_meshName == other.m_meshName && m_materialNames == other.m_materialNames;
}

/*-------------------------------------------------------------------------*/

bool
CStageSceneObjectInfo::operator!=( const CStageSceneObjectInfo& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
