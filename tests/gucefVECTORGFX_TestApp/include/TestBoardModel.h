/*
 *  gucefVECTORGFX_TestApp: Tests of the types, ports, connections and rules of a board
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

#ifndef GUCEFVECTORGFX_TESTAPP_TESTBOARDMODEL_H
#define GUCEFVECTORGFX_TESTAPP_TESTBOARDMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFVECTORGFX_H
#include "gucefVECTORGFX.h"
#define GUCEFVECTORGFX_H
#endif /* GUCEFVECTORGFX_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A board with types for the tests: "step" (input, output, two zones), "choice" (one input, an ordered output, a port that
 *  follows from a property), "source" (an output of a type that fits no other), "box" (a node whose size is a property) and
 *  the rows "check" and "tag"
 */
class CTestBoard
{
    public:

    CTestBoard( void );
    ~CTestBoard();

    GUCEF::UInt64 Add( const char* typeId, GUCEF::Float64 x, GUCEF::Float64 y, const char* title = "" );
    GUCEF::UInt64 AddRow( const char* typeId, GUCEF::UInt64 nodeId, const char* zoneId, const char* title = "" );
    GUCEF::UInt64 Connect( GUCEF::UInt64 sourceId, GUCEF::UInt64 targetId, const char* sourcePort = "out", const char* targetPort = "in" );
    bool Set( GUCEF::UInt64 id, const GUCEF::CORE::CString& property, const GUCEF::VECTORGFX::CSceneValue& value );
    bool Propose( const GUCEF::VECTORGFX::CSceneOperation& batch );

    /** The pixel at a part of the element: 0.5, 0.5 for its middle */
    void GetPixel( GUCEF::UInt64 id, GUCEF::Float64 partX, GUCEF::Float64 partY, GUCEF::Float64& x, GUCEF::Float64& y ) const;
    bool GetPortPixel( GUCEF::UInt64 id, const char* portId, GUCEF::Float64& x, GUCEF::Float64& y ) const;

    bool Pointer( GUCEF::VECTORGFX::EBoardInputEventType type, GUCEF::Float64 x, GUCEF::Float64 y );
    /** Down, three moves and up; the modifiers hold for all */
    void Drag( GUCEF::Float64 fromX, GUCEF::Float64 fromY, GUCEF::Float64 toX, GUCEF::Float64 toY );
    void Click( GUCEF::Float64 x, GUCEF::Float64 y );
    bool Key( const char* name, bool control = false );

    const GUCEF::VECTORGFX::CSceneElement* Find( GUCEF::UInt64 id ) const;
    bool HasPosition( GUCEF::UInt64 id, GUCEF::Float64 x, GUCEF::Float64 y ) const;
    GUCEF::UInt32 CountOf( const GUCEF::CORE::CString& typeId ) const;

    /** Every order key, or every position, as one text */
    GUCEF::CORE::CString GetAll( const GUCEF::CORE::CString& property ) const;
    GUCEF::CORE::CString GetOrders( void ) const;
    GUCEF::CORE::CString GetPlaces( void ) const;

    GUCEF::VECTORGFX::CSceneDocument document;
    GUCEF::VECTORGFX::CBoardContext context;
    GUCEF::VECTORGFX::CBoardController* board;
    GUCEF::VECTORGFX::CBoardChangeOutcome outcome;
    bool shift;
    bool control;
    bool alt;

    private:

    CTestBoard( const CTestBoard& src );
    CTestBoard& operator=( const CTestBoard& src );
};

/** Loads the codec for JSON; false when it is not there */
bool LoadJsonCodec( void );

/*-------------------------------------------------------------------------*/

/** Tests the types, ports, connections and rules of a board */
void PerformBoardModelTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEFVECTORGFX_TESTAPP_TESTBOARDMODEL_H ? */
