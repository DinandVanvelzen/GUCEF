/*
 *  assetpluginBLEND: One layer of the custom data of a mesh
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATALAYER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATALAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  A layer of a CustomData struct of a mesh: the type (CD_PROP_FLOAT3, CD_MLOOPUV ... as numbers), the name, and where
 *  the data of the layer is in the file. The element count of the layer is the count of the domain it belongs to.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendCustomDataLayer
{
    public:

    CBlendCustomDataLayer( void );

    CBlendCustomDataLayer( Int32 type, const CORE::CString& name, UInt64 dataOffset, UInt64 availableBytes );

    Int32 GetType( void ) const;
    const CORE::CString& GetName( void ) const;

    /** The file offset of the first element, 0 for a layer without data */
    UInt64 GetDataOffset( void ) const;

    /** The bytes from the first element to the end of its block */
    UInt64 GetAvailableBytes( void ) const;

    bool HasData( void ) const;

    private:

    Int32 m_type;
    CORE::CString m_name;
    UInt64 m_dataOffset;
    UInt64 m_availableBytes;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCUSTOMDATALAYER_H ? */
