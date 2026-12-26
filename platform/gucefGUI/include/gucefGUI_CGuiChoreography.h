/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CGUICHOREOGRAPHY_H
#define GUCEF_GUI_CGUICHOREOGRAPHY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_GUI_CGUICHOREOGRAPHYSTEP_H
#include "gucefGUI_CGuiChoreographyStep.h"
#define GUCEF_GUI_CGUICHOREOGRAPHYSTEP_H
#endif /* GUCEF_GUI_CGUICHOREOGRAPHYSTEP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Ordered sequence of CGuiChoreographyStep items with name, deterministic seed,
 *  and optional metadata, serializable via CORE::CDataNode.
 */
class GUCEF_GUI_PUBLIC_CPP CGuiChoreography : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< CGuiChoreographyStep > TStepVector;

    CGuiChoreography( void );

    CGuiChoreography( const CGuiChoreography& src );

    virtual ~CGuiChoreography();

    CGuiChoreography& operator=( const CGuiChoreography& src );

    bool operator==( const CGuiChoreography& other ) const;

    bool operator!=( const CGuiChoreography& other ) const;

    void SetName( const CString& name );

    const CString& GetName( void ) const;

    void SetSeed( UInt32 seed );

    UInt32 GetSeed( void ) const;

    void SetMetadata( const CORE::CValueList& metadata );

    CORE::CValueList& GetMetadata( void );

    const CORE::CValueList& GetMetadata( void ) const;

    void AddStep( const CGuiChoreographyStep& step );

    void ClearSteps( void );

    UInt32 GetStepCount( void ) const;

    const CGuiChoreographyStep& GetStep( UInt32 index ) const;

    const TStepVector& GetSteps( void ) const;

    void Clear( void );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    static bool ValueListsEqual( const CORE::CValueList& lhs, const CORE::CValueList& rhs );

    CString m_name;
    UInt32 m_seed;
    CORE::CValueList m_metadata;
    TStepVector m_steps;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CGUICHOREOGRAPHY_H ? */
