/*
 *  assetpluginMAX: the geometry of an Editable Poly or Editable Mesh of a 3ds Max file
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

#include "assetpluginMAX_CMaxGeometry.h"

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

CMaxGeometry::CMaxGeometry( void )
    : positions()
    , polygons()
    , channels()
    , normalSpec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CMaxGeometry::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( positions.size() / 3 );
}

/*-------------------------------------------------------------------------*/

const CMaxMapChannel*
CMaxGeometry::FindChannel( Int32 channel ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<channels.size(); ++c )
        if ( channels[ c ].channel == channel )
            return &channels[ c ];
    return GUCEF_NULL;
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
