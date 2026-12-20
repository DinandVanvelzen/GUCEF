/*
 *  assetcookerOGRECOMMON: The plain values of the cooked materials that a sequence can move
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
#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Which plain values (factors) of the materials of a scene the cooked materials keep as values that a runtime can change, for the
 *  material tracks of CSequenceCook. The names of the factors are those of SFX::CLevelSequenceDefinition. A cooked material can hold a factor
 *  under the name of another one (an unlit surface that is drawn by its emission) and with a scale (the strength of the emission).
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CMaterialFactors
{
    public:

    class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CTarget
    {
        public:

        CTarget( const CORE::CString& cookedMaterial, const CORE::CString& parameter, Float32 scale );

        const CORE::CString& GetCookedMaterial( void ) const;

        /** The factor of the cooked material that holds the value */
        const CORE::CString& GetParameter( void ) const;

        /** What the value of the source is multiplied by */
        Float32 GetScale( void ) const;

        private:

        CORE::CString m_cookedMaterial;
        CORE::CString m_parameter;
        Float32 m_scale;
    };
    typedef GUCEF::vector< CTarget > TTargetVector;

    CMaterialFactors( void );

    /** The components 'first' to 'first' + 'count' - 1 of the factor of a material of the scene are those of 'parameter' of the cooked material */
    void Add( Int32 material, const CORE::CString& factor, UInt32 first, UInt32 count, const CORE::CString& cookedMaterial, const CORE::CString& parameter, Float32 scale );

    /** What holds a component of a factor of a material of the scene, NULL when nothing does */
    const TTargetVector* Find( Int32 material, const CORE::CString& factor, UInt32 component ) const;

    private:

    typedef GUCEF::map< CORE::CString, TTargetVector > TTargetMap;     /**< by the material, the component and the name of the factor */

    static CORE::CString GetKey( Int32 material, const CORE::CString& factor, UInt32 component );

    TTargetMap m_targets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H ? */
