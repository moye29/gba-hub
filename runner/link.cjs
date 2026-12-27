// Compile path.S first. Re-link only the path slot of each matching retail-card homebrew build.
const fs=require('fs'), crypto=require('crypto'), assert=require('assert');
const sha=b=>crypto.createHash("sha256").update(b).digest("hex").toUpperCase();
function crc(b){let v=-1;for(let x of b){v^=x;for(let i=0;i<8;i++)v=(v>>>1)^((v&1)?0xedb88320:0)}return (~v)>>>0}
const hashes=[
[3,0x9e28,'0C81D3722A01C608CD9F8EA513436A27B2D02E7A7F4F747840A442267DD1D4F1'],
[9,0x168f8,'BA62EE1FD5BEA5F57A08D015D9833B73FD4B9B4DB9C484E6584E5C7B53F4B01D'],
[7,0x16950,'5A0D6A5B9A1266838C8627B4302ED88EB4FA976D1010AD4AA55CCF6E4F820C49']]
for(let [id,offset,expected] of hashes){
 const original=fs.readFileSync(id+'.nds'), bin=fs.readFileSync(id===3?'3.bin':'9.bin');
 assert.equal(sha(original),expected);
 assert.equal(sha(bin),id===3?'F47116AE6A6E197841A067831A150DEA2BD24EFFE9B7094E1C9AF1DE2DE84958':'2C7D6315D932384D3BDC56AA607FC0B4572C1DB91EE173D1CDF4279D596A1229');
 const start=original.readUInt32LE(32)+offset;
 assert(start+bin.length<original.readUInt32LE(48));
 const result=Buffer.from(original);bin.copy(result,start);
 const dest='r'+id+'.nds';
 if(!fs.existsSync(dest))fs.writeFileSync(dest,result,{flag:'wx'});
 assert(fs.readFileSync(dest).equals(result));
 console.log(dest,sha(result),crc(original),crc(result));
}