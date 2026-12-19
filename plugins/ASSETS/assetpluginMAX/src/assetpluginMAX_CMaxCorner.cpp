/*
 *  assetpluginMAX: the key of a vertex of a mesh built from a polygon of a 3ds Max file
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

#include "assetpluginMAX_CMaxCorner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaxCorner::CMaxCorner( void )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<KeySize; ++v )
        m_values[ v ] = 0;
}

/*-------------------------------------------------------------------------*/

void
CMaxCorner::SetValue( UInt32 slot, UInt32 value )
{GUCEF_TRACE;

    if ( slot < KeySize )
        m_values[ slot ] = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaxCorner::GetValue( UInt32 slot ) const
{GUCEF_TRACE;

    return slot < KeySize ? m_values[ slot ] : 0;
}

/*-------------------------------------------------------------------------*/

bool
CMaxCorner::operator<( const CMaxCorner& other ) const
{GUCEF_TRACE;

    for ( UInt32 v=0; v<KeySize; ++v )
        if ( m_values[ v ] != other.m_values[ v ] )
            return m_values[ v ] < other.m_values[ v ];
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
