/*
 *  assetpluginBLEND: The custom data layers of a mesh domain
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATA_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATALAYER_H
#include "assetpluginBLEND_CBlendCustomDataLayer.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATALAYER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATALAYER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The layers of a CustomData struct (the vertex, edge, face, corner data of a mesh). Meshes of Blender 2.8 up to 4.4
 *  keep every array of the mesh in these layers: positions, indices, UV maps, colours, flags. The layer types are the
 *  numbers of the CD_ enum of Blender, which has not changed the numbers of existing types.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendCustomData
{
    public:

    /** The types that the readers use */
    enum EType
    {
        TYPE_MVERT          = 0,
        TYPE_MDEFORMVERT    = 2,
        TYPE_MEDGE          = 3,
        TYPE_MFACE          = 4,
        TYPE_MTFACE         = 5,
        TYPE_MCOL           = 6,
        TYPE_PROP_INT32     = 11,
        TYPE_MLOOPUV        = 16,
        TYPE_PROP_BYTE_COLOR= 17,
        TYPE_MPOLY          = 25,
        TYPE_MLOOP          = 26,
        TYPE_CUSTOMLOOPNORMAL = 41,
        TYPE_PROP_INT32_2D  = 46,
        TYPE_PROP_COLOR     = 47,
        TYPE_PROP_FLOAT3    = 48,
        TYPE_PROP_FLOAT2    = 49,
        TYPE_PROP_BOOL      = 50
    };

    CBlendCustomData( void );

    /** Reads the layers of a CustomData struct; false when the view is not one */
    bool Read( const CBlendStructView& customData );

    UInt32 GetLayerCount( void ) const;
    const CBlendCustomDataLayer& GetLayer( UInt32 index ) const;

    /** The first layer of the type with the name; an empty name matches every layer of the type. NULL when there is none */
    const CBlendCustomDataLayer* FindLayer( Int32 type, const CORE::CString& name = CORE::CString::Empty ) const;

    /** The layers of a type, in the order of the file */
    UInt32 FindLayers( Int32 type, GUCEF::vector< const CBlendCustomDataLayer* >& layers ) const;

    private:

    GUCEF::vector< CBlendCustomDataLayer > m_layers;
    CBlendCustomDataLayer m_none;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATA_H ? */
