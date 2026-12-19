/*
 *  AssetConverterLib: a bone of a vertex with its weight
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

#include "AssetConverterLib_CSkinInfluence.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkinInfluence::CSkinInfluence( void )
    : m_joint( 0 )
    , m_weight( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkinInfluence::CSkinInfluence( UInt32 joint, Float32 weight )
    : m_joint( joint )
    , m_weight( weight )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CSkinInfluence::GetJoint( void ) const
{GUCEF_TRACE;

    return m_joint;
}

/*-------------------------------------------------------------------------*/

Float32
CSkinInfluence::GetWeight( void ) const
{GUCEF_TRACE;

    return m_weight;
}

/*-------------------------------------------------------------------------*/

bool
CSkinInfluence::IsStronger( const CSkinInfluence& a, const CSkinInfluence& b )
{GUCEF_TRACE;

    if ( a.m_weight != b.m_weight )
        return a.m_weight > b.m_weight;
    return a.m_joint < b.m_joint;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
