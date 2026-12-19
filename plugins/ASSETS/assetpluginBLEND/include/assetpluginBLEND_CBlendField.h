/*
 *  assetpluginBLEND: One field of a struct of the SDNA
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFIELD_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFIELD_H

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
 *  A field of a struct as the SDNA of a file describes it, with the offset and the size computed for the pointer size of
 *  that file. The name has no pointer stars, no array brackets and no function pointer syntax: those are the facts
 *  IsPointer(), GetPointerDepth(), IsFunctionPointer() and the array dimensions.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendField
{
    public:

    CBlendField( void );

    typedef GUCEF::vector< UInt32 > TDimensionVector;

    CBlendField( const CORE::CString& name, const CORE::CString& typeName, Int32 structIndex, UInt32 offset, UInt32 size, UInt32 elementSize, UInt32 pointerDepth, bool isFunctionPointer, const TDimensionVector& dimensions );

    const CORE::CString& GetName( void ) const;

    /** The name of the type: "float", "int", "char", "Object", "ListBase" */
    const CORE::CString& GetTypeName( void ) const;

    /** The index of the struct of the type, -1 for a basic type */
    Int32 GetStructIndex( void ) const;

    /** The offset in the struct of the field */
    UInt32 GetOffset( void ) const;

    /** The bytes of the whole field, with all its array elements */
    UInt32 GetSize( void ) const;

    /** The bytes of one element: the pointer size for a pointer, else the size of the type */
    UInt32 GetElementSize( void ) const;

    /** The number of array elements, 1 for a field that is not an array */
    UInt32 GetElementCount( void ) const;

    bool IsPointer( void ) const;
    UInt32 GetPointerDepth( void ) const;
    bool IsFunctionPointer( void ) const;
    bool IsArray( void ) const;

    /** The number of array dimensions: 0 for a field that is not an array */
    UInt32 GetDimensionCount( void ) const;

    /** The length of an array dimension, 1 for a dimension that is not there */
    UInt32 GetDimension( UInt32 index ) const;

    private:

    CORE::CString m_name;
    CORE::CString m_typeName;
    Int32 m_structIndex;
    UInt32 m_offset;
    UInt32 m_size;
    UInt32 m_elementSize;
    UInt32 m_pointerDepth;
    bool m_isFunctionPointer;
    TDimensionVector m_dimensions;
    UInt32 m_elementCount;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFIELD_H ? */
