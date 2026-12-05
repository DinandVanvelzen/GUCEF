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

#ifndef GUCEF_ASSETSTORE_CASSETANIMATIONPROPS_H
#define GUCEF_ASSETSTORE_CASSETANIMATIONPROPS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */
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
 *  The typed properties of an animation asset: columns of the table asset_animation_props. An asset of the kind
 *  "animation-clip" (a clip that a conversion made) has the members from 'clipSpace' on as well; its columns are those
 *  of the table asset_clip_props. An ordinary animation leaves them empty
 *  and does not serialize them.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetAnimationProps : public CORE::CIDataNodeSerializable
{
    public:

    bool isSet;
    Float64 lengthSeconds;
    Float64 frameRate;
    CORE::CString skeleton;                      /**< the name of the skeleton it fits, when known; of a clip the skeleton file it was made from */
    CORE::CString clipSpace;                     /**< "role" or "skeleton"; empty for an animation that is no clip */
    CORE::CString rigProfile;                    /**< the rig profile of a role space clip */
    CORE::CString::StringVector tags;            /**< tag paths such as "humanoid/locomotion/run", in the order of the clip: the first one is the primary one */
    bool loop;
    CORE::CString rootMotion;                    /**< "none", "xz", "xz+yaw", "full", ... as the converter describes it */
    CORE::CString additive;                      /**< "none", or the kind of reference of an additive clip */
    CORE::CString sourceAssetId;                 /**< the asset of the same pack that the clip was converted from */

    CAssetAnimationProps( void );
    virtual ~CAssetAnimationProps() GUCEF_VIRTUAL_OVERRIDE;

    /** Every member back to its default */
    void Clear( void );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETANIMATIONPROPS_H ? */
