/*
 *  AssetConverterLib: an effective value of a platform profile with its origin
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

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H
#define ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#include "AssetConverterLib_EPackTypes.h"
#define ASSETCONVERTERLIB_EPACKTYPES_H
#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** an effective value of a platform profile with its origin */
class ASSETCONVERTERLIB_PUBLIC_CPP CPlatformProfileValue
{
    public:

    CPlatformProfileValue( void );

    /** Member names with "." between them, such as "defaults.image.photo" */
    const CORE::CString& GetPath( void ) const { return m_path; }
    void SetPath( const CORE::CString& value ) { m_path = value; }

    /** A list is given as its JSON text */
    const CORE::CVariant& GetValue( void ) const { return m_value; }
    void SetValue( const CORE::CVariant& value ) { m_value = value; }

    TPackValueLayer GetLayer( void ) const { return m_layer; }
    void SetLayer( TPackValueLayer value ) { m_layer = value; }

    /** The id of the profile, the variant, the pack, the item or the step */
    const CORE::CString& GetOrigin( void ) const { return m_origin; }
    void SetOrigin( const CORE::CString& value ) { m_origin = value; }

    /** Of a value of a profile; an estimate for a value without a mark and for the other layers */
    TPlatformValueSource GetSource( void ) const { return m_source; }
    void SetSource( TPlatformValueSource value ) { m_source = value; }

    /** The document the value was read in */
    const CORE::CString& GetReference( void ) const { return m_reference; }
    CORE::CString& GetReference( void ) { return m_reference; }
    void SetReference( const CORE::CString& value ) { m_reference = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_path;
    CORE::CVariant m_value;
    TPackValueLayer m_layer;
    CORE::CString m_origin;
    TPlatformValueSource m_source;
    CORE::CString m_reference;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPlatformProfileValue > TPlatformProfileValueVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H ? */
