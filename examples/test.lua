-- _G.sol_lib = "./build/libsol.so"

local sol = require("extras.sol")

local function dump(value, indent)
	indent = indent or 0

	local prefix = string.rep("  ", indent)

	if getmetatable(value) == sol.Value then
		local kind = value:type()

		if kind == "null" then
			print(prefix .. "null")
		elseif kind == "array" then
			dump(value:get(), indent)
		elseif kind == "object" then
			dump(value:get(), indent)
		else
			print(prefix .. tostring(value:get()))
		end
	elseif getmetatable(value) == sol.Array then
		for i = 1, value:size() do
			local child = value:at(i)

			if child:type() == "array" or child:type() == "object" then
				print(prefix .. i .. " = {")
				dump(child, indent + 1)
				print(prefix .. "}")
			else
				print(prefix .. i .. " = " .. tostring(child))
			end
		end
	elseif getmetatable(value) == sol.Object then
		for i = 1, value:size() do
			local entry = value:entry(i)
			local child = entry:value()
			local key = entry:key()

			if child:type() == "array" or child:type() == "object" then
				print(prefix .. key .. " = {")
				dump(child, indent + 1)
				print(prefix .. "}")
			else
				print(prefix .. key .. " = " .. tostring(child))
			end
		end
	end
end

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
        NaN
        infinite
        -infinite
    ]
    empty {}
}
]]

local v, e = sol.parse(src)

if e then
	print(e)
	return
end

local fmt = {
	key_value_separator = " ",
	separator = " ",
	indent = "\t",
	quote_keys = false,
	trailing_separator = false,
}

local result, err = sol.stringify(v, fmt)

if err then
	print(err)
else
	print(result)
end

print("\nParsed structure:")
dump(v)
