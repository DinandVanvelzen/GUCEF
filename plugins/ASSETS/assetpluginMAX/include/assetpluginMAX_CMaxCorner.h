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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXCORNER_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXCORNER_H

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
 *  What makes a corner of a polygon a vertex of the built mesh: the vertex of the geometry, its normal, the map vertex of
 *  each texture coordinate set and the map vertex of the vertex colour and of the vertex alpha. Corners with the same key share a vertex. Ordered, so it can key a map.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxCorner
{
    public:

    static const UInt32 KeySize = 10;

    CMaxCorner( void );

    /** Sets one of the KeySize numbers */
    void SetValue( UInt32 slot, UInt32 value );

    UInt32 GetValue( UInt32 slot ) const;

    /** The numbers of the key in order, the first number that differs decides */
    bool operator<( const CMaxCorner& other ) const;

    private:

    UInt32 m_values[ KeySize ];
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

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXCORNER_H ? */
