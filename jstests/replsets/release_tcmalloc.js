
(function() {
var replTest = new ReplSetTest({name: 'releaseTcmalloctest', nodes: 2});
var conns = replTest.startSet({verbose: 1});
var config = replTest.getReplSetConfig();
config.members[0].priority = 2;                                                                                            
replTest.initiate(config);
replTest.waitForState(replTest.nodes[0], ReplSetTest.State.PRIMARY);

var primary = replTest.getPrimary();
var secon = replTest.getSecondary()


// primary releaseTcmalloc need force:true
assert.CommandWorked(primary.adminCommand({releaseTcmalloc:1, force : true}));

// secondary releaseTcmalloc
assert.CommandWorked(secon.adminCommand({releaseTcmalloc:1}));

replTest.stopSet();
})();
