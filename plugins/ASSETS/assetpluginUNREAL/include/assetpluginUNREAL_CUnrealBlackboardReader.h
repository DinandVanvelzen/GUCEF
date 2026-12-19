/*
 *  assetpluginUNREAL: reader of the BlackboardData assets of Unreal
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLACKBOARDREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLACKBOARDREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#include "gucefBEHAVETREE_CBlackboardDefinition.h"
#define GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H
#include "assetpluginUNREAL_CUnrealAiAssetReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a BlackboardData export into a BEHAVETREE::CBlackboardDefinition: the entries of Keys with their EntryName,
 *  bInstanceSynced and the key type object (BlackboardKeyType_Object, _Class with their BaseClass, _Enum and _NativeEnum with
 *  EnumType and EnumName, _Vector, _Rotator, _Bool, _Int, _Float, _Name, _String), and the Parent blackboard. The keys of
 *  the parent are not copied: the parent is named, and its package is a reference of the asset.
 *  A key whose type is a class that is none of these (a key type of a game module or a Blueprint) is left out and counted by
 *  class name, GetUnsupportedKeyTypes().
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealBlackboardReader : public CUnrealAiAssetReader
{
    public:

    typedef GUCEF::map< CORE::CString, UInt32 > TClassCountMap;

    CUnrealBlackboardReader( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver );

    virtual ~CUnrealBlackboardReader();

    bool Read( UInt32 exportIndex, BEHAVETREE::CBlackboardDefinition& definition );

    /** The key type classes that were read and how many keys have each, in the order of the class names */
    const TClassCountMap& GetKeyTypeCounts( void ) const;

    /** The key type classes that cannot be converted and how many keys have each */
    const TClassCountMap& GetUnsupportedKeyTypes( void ) const;

    /** The key type of a key type class of the engine: false for a class that is not one of the key types of the engine */
    static bool GetKeyTypeOfClass( const CORE::CString& className, BEHAVETREE::TBlackboardKeyType& keyType );

    private:

    TClassCountMap m_keyTypeCounts;
    TClassCountMap m_unsupportedKeyTypes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLACKBOARDREADER_H ? */
