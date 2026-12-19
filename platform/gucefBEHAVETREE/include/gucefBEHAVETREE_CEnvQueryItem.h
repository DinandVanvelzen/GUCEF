/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CENVQUERYITEM_H
#define GUCEF_BEHAVETREE_CENVQUERYITEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_BEHAVETREE_ETYPES_H
#include "gucefBEHAVETREE_ETypes.h"
#define GUCEF_BEHAVETREE_ETYPES_H
#endif /* GUCEF_BEHAVETREE_ETYPES_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A place that an environment query considers: where it is, the object of the game that is there when it comes from
 *  the objects of a class, its score and whether it still holds after the filters.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CEnvQueryItem
{
    public:

    CEnvQueryItem( void );

    CEnvQueryItem( const MATH::TFloat32Vector3D& location, const UInt64 objectId );

    /** The location of the item */
    const MATH::TFloat32Vector3D& GetLocation( void ) const;

    void SetLocation( const MATH::TFloat32Vector3D& value );

    /** The object of the game, zero when the item is only a location */
    UInt64 GetObjectId( void ) const;

    void SetObjectId( const UInt64 value );

    /** The sum of the weighted scores of the tests */
    Float32 GetScore( void ) const;

    void SetScore( const Float32 value );

    /** False when a filter dropped the item */
    bool IsValid( void ) const;

    void SetValid( const bool value );


    private:

    MATH::TFloat32Vector3D m_location;
    UInt64 m_objectId;
    Float32 m_score;
    bool m_valid;
};

typedef GUCEF::vector< CEnvQueryItem >   TEnvQueryItemVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CENVQUERYITEM_H ? */
