/*
 *  assetpluginABC: CAbcXformReader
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCXFORMREADER_H
#define GUCEF_ASSETPLUGIN_ABC_CABCXFORMREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H
#include "assetpluginABC_CAbcCompound.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H
#include "assetpluginABC_CAbcTimeSampling.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_MACROS_H
#include "assetpluginABC_macros.h"
#define GUCEF_ASSETPLUGIN_ABC_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ABC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The transform of an Xform object: a stack of operations (scale, translate, rotate about an axis, rotate about x, y or z,
 *  and 4x4 matrix) of which the object stores the values per sample. The operations apply in the order they are stored: the
 *  matrix of the stack is the product of the matrices of the operations from the first to the last (a point is moved by the
 *  last operation first). Angles are degrees. The numbers of a 4x4 matrix are stored row by row for row vectors.
 *
 *  An Xform without values or without operations is the identity. A transform that does not inherit the transform of its
 *  parent is reported by the caller through GetInheritsTransform().
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcXformReader
{
    public:

    CAbcXformReader( void );

    ~CAbcXformReader();

    /** Opens the properties of the object; false when the object has no Xform properties */
    bool Open( const CAbcArchive& archive, UInt32 object, CORE::CString& error );

    /** The number of samples of the transform; 1 for an identity or a constant transform */
    UInt64 GetSampleCount( void ) const;

    bool IsConstant( void ) const;

    const CAbcTimeSampling& GetTimeSampling( void ) const;

    /** The matrix of a sample, in the convention of the model (column vectors); false for values that do not fit the operations */
    bool ReadMatrix( UInt64 sample, MATH::TFloat64Matrix4D& matrix ) const;

    /** Whether the transform is applied on top of the one of the parent: true unless the object says not */
    bool GetInheritsTransform( void ) const;

    /** The number of operations that have a type this reader does not know; the stack is then not read */
    UInt32 GetUnknownOperationCount( void ) const;

    private:

    CAbcXformReader( const CAbcXformReader& src );
    CAbcXformReader& operator=( const CAbcXformReader& src );

    CAbcCompound m_properties;
    CAbcCompound m_xform;
    Int32 m_valuesIndex;
    GUCEF::vector< UInt8 > m_operations;
    bool m_inheritsTransform;
    UInt32 m_unknownOperations;
    bool m_hasStack;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCXFORMREADER_H ? */
