/*
 *  assetpluginMAX: a map channel of an Editable Poly of a 3ds Max file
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXMAPCHANNEL_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXMAPCHANNEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_MAX_MACROS_H
#include "assetpluginMAX_macros.h"
#define GUCEF_ASSETPLUGIN_MAX_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAX_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A map channel of an Editable Poly: the map vertices (3 values each) and, per polygon of the geometry, the map vertex
 *  of each of its corners. Channel 1 and up are texture coordinates, 0 is the vertex colour, -1 the vertex alpha and -2 the
 *  illumination. A value type.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxMapChannel
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloatVector;

    Int32 channel;
    TFloatVector values;                        /**< 3 per map vertex */
    GUCEF::vector< TUInt32Vector > faces;       /**< per polygon the map vertex of each corner */

    CMaxMapChannel( void );

    UInt32 GetMapVertexCount( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXMAPCHANNEL_H ? */
