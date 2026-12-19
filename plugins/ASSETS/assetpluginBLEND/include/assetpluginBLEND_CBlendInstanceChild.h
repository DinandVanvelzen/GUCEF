/*
 *  assetpluginBLEND: A child object that its parent mesh instances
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCECHILD_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCECHILD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An object that a parent mesh instances at its vertices or faces: its name, the mesh of the scene that it shows, its matrix relative to the parent
 *  (the inverse of the parent matrix times the matrix of the child) and the track and up axes that orient it to a vertex normal.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendInstanceChild
{
    public:

    CBlendInstanceChild( void );

    const CORE::CString& GetName( void ) const;
    void SetName( const CORE::CString& name );

    /** The index of the mesh in the scene; -1: none */
    Int32 GetMesh( void ) const;
    void SetMesh( Int32 mesh );

    const MATH::TFloat32Matrix4D& GetRelativeMatrix( void ) const;
    void SetRelativeMatrix( const MATH::TFloat32Matrix4D& matrix );

    /** Object.trackflag: 0..2 for +X, +Y, +Z and 3..5 for -X, -Y, -Z (default +Y) */
    Int64 GetTrackAxis( void ) const;
    void SetTrackAxis( Int64 axis );

    /** Object.upflag: 0..2 for X, Y, Z (default Z) */
    Int64 GetUpAxis( void ) const;
    void SetUpAxis( Int64 axis );

    private:

    CORE::CString m_name;
    Int32 m_mesh;
    MATH::TFloat32Matrix4D m_relativeMatrix;
    Int64 m_trackAxis;
    Int64 m_upAxis;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCECHILD_H ? */
