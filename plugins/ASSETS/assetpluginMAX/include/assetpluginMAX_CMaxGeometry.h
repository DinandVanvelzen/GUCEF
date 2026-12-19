/*
 *  assetpluginMAX: the geometry of an Editable Poly of a 3ds Max file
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXGEOMETRY_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXGEOMETRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXPOLYGON_H
#include "assetpluginMAX_CMaxPolygon.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXPOLYGON_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXPOLYGON_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXMAPCHANNEL_H
#include "assetpluginMAX_CMaxMapChannel.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXMAPCHANNEL_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXMAPCHANNEL_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXNORMALSPEC_H
#include "assetpluginMAX_CMaxNormalSpec.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXNORMALSPEC_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXNORMALSPEC_H ? */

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
 *  The geometry of an Editable Poly: positions (3 values per vertex, in the space of the object), polygons and map channels.
 *  A value type.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxGeometry
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< CMaxPolygon > TPolygonVector;
    typedef GUCEF::vector< CMaxMapChannel > TMapChannelVector;

    TFloatVector positions;
    TPolygonVector polygons;
    TMapChannelVector channels;
    CMaxNormalSpec normalSpec;      /**< the normals of the mesh itself; unusable when the mesh has none */

    CMaxGeometry( void );

    UInt32 GetVertexCount( void ) const;

    /** The channel with the number; GUCEF_NULL when the geometry has none */
    const CMaxMapChannel* FindChannel( Int32 channel ) const;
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

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXGEOMETRY_H ? */
