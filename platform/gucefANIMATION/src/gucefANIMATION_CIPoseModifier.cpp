/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include "gucefANIMATION_CIPoseModifier.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIPoseModifier::CIPoseModifier( void )
    : CORE::CIConfigurable()
    , m_config()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIPoseModifier::~CIPoseModifier()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIPoseModifier::BindParameters( const CAnimationParameterBlock& /*parameters*/, CORE::CString& /*problem*/ )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CIPoseModifier::SetGroundProbe( const CIAnimationGroundProbe* /*probe*/ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
}

/*-------------------------------------------------------------------------*/

bool
CIPoseModifier::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    config.Copy( m_config );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CIPoseModifier::KeepConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    m_config.Copy( config );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
