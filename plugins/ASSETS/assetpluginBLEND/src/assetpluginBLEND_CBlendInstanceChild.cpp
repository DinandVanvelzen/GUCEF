/*
 *  assetpluginBLEND: A child object that its parent mesh instances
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
//      INCLUDES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "assetpluginBLEND_CBlendInstanceChild.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlendInstanceChild::CBlendInstanceChild( void )
    : m_name()
    , m_mesh( -1 )
    , m_relativeMatrix()
    , m_trackAxis( 1 )
    , m_upAxis( 2 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBlendInstanceChild::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CBlendInstanceChild::SetName( const CORE::CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

Int32
CBlendInstanceChild::GetMesh( void ) const
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

void
CBlendInstanceChild::SetMesh( Int32 mesh )
{GUCEF_TRACE;

    m_mesh = mesh;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Matrix4D&
CBlendInstanceChild::GetRelativeMatrix( void ) const
{GUCEF_TRACE;

    return m_relativeMatrix;
}

/*-------------------------------------------------------------------------*/

void
CBlendInstanceChild::SetRelativeMatrix( const MATH::TFloat32Matrix4D& matrix )
{GUCEF_TRACE;

    m_relativeMatrix = matrix;
}

/*-------------------------------------------------------------------------*/

Int64
CBlendInstanceChild::GetTrackAxis( void ) const
{GUCEF_TRACE;

    return m_trackAxis;
}

/*-------------------------------------------------------------------------*/

void
CBlendInstanceChild::SetTrackAxis( Int64 axis )
{GUCEF_TRACE;

    m_trackAxis = axis;
}

/*-------------------------------------------------------------------------*/

Int64
CBlendInstanceChild::GetUpAxis( void ) const
{GUCEF_TRACE;

    return m_upAxis;
}

/*-------------------------------------------------------------------------*/

void
CBlendInstanceChild::SetUpAxis( Int64 axis )
{GUCEF_TRACE;

    m_upAxis = axis;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
