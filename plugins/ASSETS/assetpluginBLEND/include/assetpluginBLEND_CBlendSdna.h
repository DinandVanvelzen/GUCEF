/*
 *  assetpluginBLEND: The struct catalogue of a Blender file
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSDNA_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSDNA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFIELD_H
#include "assetpluginBLEND_CBlendField.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFIELD_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFIELD_H ? */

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
 *  The SDNA of a Blender file: the structs with their fields (names, types, array dimensions, pointer depth), as the
 *  writer of the file knew them. The offset of a field is the sum of the sizes of the fields before it, because the
 *  SDNA is padded where it is written; pointers have the pointer size of the file. Every generation of Blender has
 *  another SDNA, so the readers find fields by name and never by a fixed layout.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendSdna
{
    public:

    CBlendSdna( void );

    /** Reads the "SDNA" record (the data of the DNA1 block); false and an error text when it is not a consistent catalogue */
    bool Parse( const UInt8* data, UInt64 size, UInt32 pointerSize, bool isLittleEndian, CORE::CString& error );

    void Clear( void );

    UInt32 GetStructCount( void ) const;

    /** The index of the struct with the name, -1 when the file has none */
    Int32 FindStruct( const CORE::CString& name ) const;

    const CORE::CString& GetStructName( UInt32 structIndex ) const;

    /** The size in bytes of one struct of the file */
    UInt32 GetStructSize( UInt32 structIndex ) const;

    UInt32 GetFieldCount( UInt32 structIndex ) const;

    const CBlendField& GetField( UInt32 structIndex, UInt32 fieldIndex ) const;

    /** The field with the name (without pointer stars and array brackets), NULL when the struct has none */
    const CBlendField* FindField( UInt32 structIndex, const CORE::CString& name ) const;

    private:

    typedef GUCEF::vector< CBlendField > TFieldVector;
    typedef GUCEF::map< CORE::CString, Int32 > TNameMap;

    static bool ReadDecoratedName( const CORE::CString& decorated, CORE::CString& name, UInt32& pointerDepth, bool& isFunctionPointer, CBlendField::TDimensionVector& dimensions );

    private:

    CORE::CString::StringVector m_structNames;
    GUCEF::vector< UInt32 > m_structSizes;
    GUCEF::vector< TFieldVector > m_structFields;
    GUCEF::vector< TNameMap > m_fieldIndices;
    TNameMap m_structIndices;
    CORE::CString m_empty;
    CBlendField m_emptyField;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSDNA_H ? */
