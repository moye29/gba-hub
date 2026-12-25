const fs=require('node:fs'),z=require('node:zlib'),assert=require('node:assert/strict')
const data=require('./frames.json')
assert.equal(data.length,5)
const output=data.map(s=>{
 const b=z.inflateSync(Buffer.from(s,'base64'))
 assert.equal(b.length,50230)
 assert.equal(b.toString('ascii',0,2),'BM')
 for(const [offset,val] of [[10,1078],[18,256],[22,192],[28,8],[30,0]])assert.equal(b.readUInt32LE(offset),val)
 for(let y=0;y<192;y++)for(let x=0;x<256;x++)
  assert.equal(b[1078+y*256+x]===0,x>=8&&x<248&&y>=16&&y<176)
 return '{'+b.join(',')+'}'
})
fs.writeFileSync('source/frames.h','static const unsigned char frames[5][50230]={\n'+output.join(',\n')+'\n};\n')
console.log('Verified 5 borders')
