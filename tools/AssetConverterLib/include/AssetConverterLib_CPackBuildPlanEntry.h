/*
 *  AssetConverterLib: an entry of an output of a build plan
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANENTRY_H
#define ASSETCONVERTERLIB_CPACKBUILDPLANENTRY_H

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

/** an entry of an output of a build plan */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildPlanEntry
{
    public:

    CPackBuildPlanEntry( void );

    const CORE::CString& GetPackPath( void ) const { return m_packPath; }
    void SetPackPath( const CORE::CString& value ) { m_packPath = value; }

    const CORE::CString& GetItemId( void ) const { return m_itemId; }
    void SetItemId( const CORE::CString& value ) { m_itemId = value; }

    /** For an entry that came with another item: that item */
    const CORE::CString& GetOwnerItemId( void ) const { return m_ownerItemId; }
    void SetOwnerItemId( const CORE::CString& value ) { m_ownerItemId = value; }

    /** The step that makes the file */
    const CORE::CString& GetStepId( void ) const { return m_stepId; }
    void SetStepId( const CORE::CString& value ) { m_stepId = value; }

    /** The file of the result of the step, empty for its main file */
    const CORE::CString& GetFile( void ) const { return m_file; }
    void SetFile( const CORE::CString& value ) { m_file = value; }

    const CORE::CString& GetFormat( void ) const { return m_format; }
    void SetFormat( const CORE::CString& value ) { m_format = value; }

    TPackItemStatus GetStatus( void ) const { return m_status; }
    void SetStatus( TPackItemStatus value ) { m_status = value; }

    /** 0 when it is not known */
    UInt64 GetSize( void ) const { return m_size; }
    void SetSize( UInt64 value ) { m_size = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_packPath;
    CORE::CString m_itemId;
    CORE::CString m_ownerItemId;
    CORE::CString m_stepId;
    CORE::CString m_file;
    CORE::CString m_format;
    TPackItemStatus m_status;
    UInt64 m_size;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildPlanEntry > TPackBuildPlanEntryVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANENTRY_H ? */
