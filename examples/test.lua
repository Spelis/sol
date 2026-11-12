local function dump(tbl, indent)
	indent = indent or 0

	for k, v in pairs(tbl) do
		local prefix = string.rep("  ", indent)

		if type(v) == "table" then
			if tostring(v) == "null" then
				print(prefix .. tostring(k) .. " = null")
			else
				print(prefix .. tostring(k) .. " = {")
				dump(v, indent + 1)
				print(prefix .. "}")
			end
		else
			print(prefix .. tostring(k) .. " = " .. tostring(v))
		end
	end
end

-- set this appropriately, or use `nil` for "sol"
-- assumes this lua script is ran from the repo root.
_G.sol_lib = "./build/libsol.so"

-- might have a different require depending on how you run it
local sol = require("extras.sol")

local src = [[
{
	name "Spelis"
	balls null
	list [
		4845
		1913
		2790
		5267
		"hello"
		true
		false
		null
		0.2
	]
	empty {}
}
]]

local v, e = sol.parse(src)

local fmt = sol.FormatOptions({
	key_value_separator = " ",
	separator = " ",
	indent = "\t",
	-- newline = "\n", // doesn't need all the options
	quote_keys = false,
	trailing_separator = false,
})

if e then
	print(dump(e))
elseif v then
	v, e = sol.stringify(v, fmt)
	if e then
		print(dump(e))
	elseif v then
		print(v)
	end
end
