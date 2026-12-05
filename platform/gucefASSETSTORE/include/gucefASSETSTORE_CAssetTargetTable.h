/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#define GUCEF_ASSETSTORE_CASSETTARGETTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETTARGET_H
#include "gucefASSETSTORE_CAssetTarget.h"
#define GUCEF_ASSETSTORE_CASSETTARGET_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The targets of the store: per rendering engine the area of a storage location that holds its cooked files and the cooker
 *  that writes them (CAssetTarget). Built in: "ogre" in "gucef-ogre3d" by "assetcookerOGRE", enabled and the default target,
 *  and "ogrenext" in "gucef-ogrenext" by "assetcookerOGRENEXT", disabled. A configuration can add targets and enable or
 *  disable them, but not change the area or cooker of a target the table has, nor use the name of another area of a
 *  location (original, intermediate, staging, generations, revisions) or of another target.
 *
 *  Serialized as an object with an array "targets" of the rows.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetTargetTable : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< CAssetTarget > TTargetVector;

    static const CORE::CString DefaultTargetId;     /**< "ogre": the target of the cooked area the store had before targets */

    CAssetTargetTable( void );
    virtual ~CAssetTargetTable() GUCEF_VIRTUAL_OVERRIDE;

    /** No rows */
    void Clear( void );

    /** The built-in rows only */
    void LoadBuiltIn( void );

    /** The document of the built-in rows */
    static void GetBuiltInDocument( CORE::CDataNode& document );

    /** Applies the rows of a configuration (an object with an array "targets", or the array itself); false with the problem, and the table unchanged, for a row that is refused */
    bool ApplyConfiguration( const CORE::CDataNode& configuration, CORE::CString& problem );

    /** The row of the target, GUCEF_NULL when there is none */
    const CAssetTarget* Find( const CORE::CString& targetId ) const;

    /** The row whose area has the name, GUCEF_NULL when there is none */
    const CAssetTarget* FindByArea( const CORE::CString& area ) const;

    /** The area of an enabled target; empty for an unknown or disabled one */
    CORE::CString GetEnabledArea( const CORE::CString& targetId ) const;

    /** Whether the name is the area of an enabled target */
    bool IsEnabledTargetArea( const CORE::CString& area ) const;

    /** The areas of the enabled targets, in the order of the table */
    void GetEnabledAreas( CORE::CString::StringVector& areas ) const;

    const TTargetVector& GetTargets( void ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    TTargetVector m_targets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETTARGETTABLE_H ? */
