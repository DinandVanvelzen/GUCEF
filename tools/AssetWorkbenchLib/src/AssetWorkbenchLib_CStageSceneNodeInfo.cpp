/*
 *  AssetWorkbenchLib: one node of the tree of a scene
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

#include "AssetWorkbenchLib_CStageSceneNodeInfo.h"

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

CStageSceneNodeInfo::CStageSceneNodeInfo( void )
    : m_id( (UInt32) NoNodeId )
    , m_parentId( (UInt32) NoNodeId )
    , m_name()
    , m_localTransform()
    , m_objects()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CStageSceneNodeInfo::GetId( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

void
CStageSceneNodeInfo::SetId( UInt32 id )
{GUCEF_TRACE;

    m_id = id;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageSceneNodeInfo::GetParentId( void ) const
{GUCEF_TRACE;

    return m_parentId;
}

/*-------------------------------------------------------------------------*/

void
CStageSceneNodeInfo::SetParentId( UInt32 parentId )
{GUCEF_TRACE;

    m_parentId = parentId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStageSceneNodeInfo::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CStageSceneNodeInfo::SetName( const CORE::CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

const MATH::CTTransform3D< Float32 >&
CStageSceneNodeInfo::GetLocalTransform( void ) const
{GUCEF_TRACE;

    return m_localTransform;
}

/*-------------------------------------------------------------------------*/

void
CStageSceneNodeInfo::SetLocalTransform( const MATH::CTTransform3D< Float32 >& value )
{GUCEF_TRACE;

    m_localTransform = value;
}

/*-------------------------------------------------------------------------*/

void
CStageSceneNodeInfo::AddObject( const CStageSceneObjectInfo& object )
{GUCEF_TRACE;

    m_objects.push_back( object );
}

/*-------------------------------------------------------------------------*/

const CStageSceneNodeInfo::TObjectVector&
CStageSceneNodeInfo::GetObjects( void ) const
{GUCEF_TRACE;

    return m_objects;
}

/*-------------------------------------------------------------------------*/

bool
CStageSceneNodeInfo::operator==( const CStageSceneNodeInfo& other ) const
{GUCEF_TRACE;

    return m_id == other.m_id && m_parentId == other.m_parentId && m_name == other.m_name &&
           m_localTransform == other.m_localTransform && m_objects == other.m_objects;
}

/*-------------------------------------------------------------------------*/

bool
CStageSceneNodeInfo::operator!=( const CStageSceneNodeInfo& other ) const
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
