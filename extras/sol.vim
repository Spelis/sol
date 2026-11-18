" Vim syntax file
" Language: SOL

if exists("b:current_syntax")
  finish
endif

" Comments
syntax match solComment "//.*$" contains=@Spell

" Strings
syntax region solString
      \ start=/"/
      \ skip=/\\./
      \ end=/"/
      \ contains=solEscape,@Spell

" Characters
" SOL character literals have no closing apostrophe.
syntax match solCharacter /'\%([^\\[:space:]]\|\\.\)/ contains=solEscape

" Escapes
syntax match solEscape /\\[0abfnrtv\\'"]/ contained

" Numbers
" Hexadecimal
syntax match solNumber /[+-]\?\<0[xX][0-9a-fA-F]\%(_\?[0-9a-fA-F]\)*\>/

" Binary
syntax match solNumber /[+-]\?\<0[bB][01]\%(_\?[01]\)*\>/

" Octal
syntax match solNumber /[+-]\?\<0[oO][0-7]\%(_\?[0-7]\)*\>/

" Floating-point numbers
" Supports: 1.0, .5, 1., 1e10, 1.5e-10
syntax match solFloat /[+-]\?\%(\<[0-9]\%(_\?[0-9]\)*\)\?\.[0-9]\?\%(_\?[0-9]\)*\%([eE][+-]\?[0-9]\%(_\?[0-9]\)*\)\?/
syntax match solFloat /[+-]\?\<[0-9]\%(_\?[0-9]\)*[eE][+-]\?[0-9]\%(_\?[0-9]\)*\>/

" Decimal integers
syntax match solNumber /[+-]\?\<[0-9]\%(_\?[0-9]\)*\>/

" Booleans and null
syntax keyword solBoolean true false
syntax keyword solNull null

" Identifiers
syntax match solIdentifier /\<[a-zA-Z_][a-zA-Z0-9_]*\>/

" Structure
syntax match solDelimiter /[{}\[\]]/
syntax match solOperator /=/
syntax match solComma /,/

" Highlight links
highlight default link solComment Comment
highlight default link solString String
highlight default link solCharacter Character
highlight default link solEscape SpecialChar
highlight default link solNumber Number
highlight default link solFloat Float
highlight default link solBoolean Boolean
highlight default link solNull Constant
highlight default link solIdentifier Identifier
highlight default link solDelimiter Delimiter
highlight default link solOperator Operator
highlight default link solComma Delimiter

let b:current_syntax = "sol"
